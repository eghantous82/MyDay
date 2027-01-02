#include "MyDayApplication.h"

#include <iostream>
#include <sstream>
#include <iomanip>
#include <map>

const int FONT_HEIGHT = 20;
#ifdef ARDUINO
#define printString print
#include <GxEPD2_BW.h>
#endif

void MyDayApplication::renderMlbInfo(Adafruit_GFX& display) {

    _lastMlbRunTime = time(NULL);
    std::vector<MlbApi::TeamStanding> alEastStandings;
    std::vector<MlbApi::WildCardStanding> wildCardStandings;
    alEastStandings.reserve(5);
    getMlbInfo(alEastStandings, wildCardStandings);
    int x = display.getCursorX();
    int y = display.getCursorY() - FONT_HEIGHT;
    bool isFirst = true;
    for (const auto& team : alEastStandings) {
        std::ostringstream oss;
        oss << std::left << std::setw(3) << team.Team << ": " << team.Wins << "-" << team.Losses;
        if (!isFirst) {
            oss << " GB: " << std::fixed << std::setprecision(1) << team.GamesBack;
        }

        oss << " (" << (162 - team.Wins - team.Losses) << ")";
        display.printString(oss.str().c_str());
        display.setCursor(x, display.getCursorY() + FONT_HEIGHT);
        isFirst = false;
    }

    for (const auto& team : wildCardStandings) {
        std::ostringstream oss;
        oss << std::left << std::setw(3) << team.Team << ": " << team.GamesPlayed << " (" << team.WildCardGamesBack << ")";

        display.printString(oss.str().c_str());
        display.setCursor(x, display.getCursorY() + FONT_HEIGHT);
        isFirst = false;
    }

    // Display last updated time
    display.setCursor(x + _quadrantWidth - 80, y + _quadrantHeight - FONT_HEIGHT);
    struct tm* timeinfo = localtime(&_lastMlbRunTime);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%H:%M", timeinfo);
    display.printString(buffer);
}

void MyDayApplication::renderNhlInfo(Adafruit_GFX& display) {
    _lastNhlRunTime = time(NULL);
    std::map<std::string, std::vector<NhlApi::TeamStanding> > leagueStandings;
    getNhlInfo(leagueStandings);
    int x = display.getCursorX();
    int y = display.getCursorY() - FONT_HEIGHT;
    if (!leagueStandings.empty() && leagueStandings.find("Error") == leagueStandings.end()) {
        // Iterate the Atlantic and Metropolitan vectors using iterators
        // to avoid copies and out-of-range indexing if a division is
        // missing or shorter than expected. We'll walk each iterator in
        // parallel for up to four rows.
        auto atlIt = leagueStandings.find("Atlantic");
        auto metroIt = leagueStandings.find("Metropolitan");

        const auto atlEnd = (atlIt != leagueStandings.end()) ? atlIt->second.cend() : std::vector<NhlApi::TeamStanding>().cend();
        const auto metroEnd = (metroIt != leagueStandings.end()) ? metroIt->second.cend() : std::vector<NhlApi::TeamStanding>().cend();

        auto atlIter = (atlIt != leagueStandings.end()) ? atlIt->second.cbegin() : std::vector<NhlApi::TeamStanding>().cbegin();
        auto metroIter = (metroIt != leagueStandings.end()) ? metroIt->second.cbegin() : std::vector<NhlApi::TeamStanding>().cbegin();

        const size_t rows = 4;
        for (size_t row = 0; row < rows; ++row) {
            if (atlIter != atlEnd) {
                std::ostringstream oss;
                const auto& team = *atlIter;
                oss << std::left << std::setw(3) << team.Team << " " << team.Wins << "-" << team.Losses << " " << team.Points << " " << team.GamesPlayed << "";
                display.printString(oss.str().c_str());
                ++atlIter;
            }

            display.setCursor(x + _quadrantWidth/2, display.getCursorY());

            if (metroIter != metroEnd) {
                std::ostringstream oss;
                const auto& team = *metroIter;
                oss << std::left << std::setw(3) << team.Team << " " << team.Wins << "-" << team.Losses << " " << team.Points << " " << team.GamesPlayed << "";
                display.printString(oss.str().c_str());
                ++metroIter;
            }

            display.setCursor(x, display.getCursorY() + FONT_HEIGHT);
        }
        display.setCursor(x, display.getCursorY() + FONT_HEIGHT); // Extra space between divisions

        // Iterate Central and Pacific divisions in parallel using iterators
        auto centIt = leagueStandings.find("Central");
        auto pacIt = leagueStandings.find("Pacific");

        const auto centEnd = (centIt != leagueStandings.end()) ? centIt->second.cend() : std::vector<NhlApi::TeamStanding>().cend();
        const auto pacEnd = (pacIt != leagueStandings.end()) ? pacIt->second.cend() : std::vector<NhlApi::TeamStanding>().cend();

        auto centIter = (centIt != leagueStandings.end()) ? centIt->second.cbegin() : std::vector<NhlApi::TeamStanding>().cbegin();
        auto pacIter = (pacIt != leagueStandings.end()) ? pacIt->second.cbegin() : std::vector<NhlApi::TeamStanding>().cbegin();

        const size_t rows2 = 4;
        for (size_t row = 0; row < rows2; ++row) {
            if (centIter != centEnd) {
                std::ostringstream oss;
                const auto& team = *centIter;
                oss << std::left << std::setw(3) << team.Team << " " << team.Wins << "-" << team.Losses << " " << team.Points << " " << team.GamesPlayed << "";
                display.printString(oss.str().c_str());
                ++centIter;
            }
            display.setCursor(x + 200, display.getCursorY());
            if (pacIter != pacEnd) {
                std::ostringstream oss;
                const auto& team = *pacIter;
                oss << std::left << std::setw(3) << team.Team << " " << team.Wins << "-" << team.Losses << " " << team.Points << " " << team.GamesPlayed << "";
                display.printString(oss.str().c_str());
                ++pacIter;
            }
            display.setCursor(x, display.getCursorY() + FONT_HEIGHT);
        }
    }

    else if(leagueStandings.find("Error") != leagueStandings.end()) {
        display.printString(leagueStandings["Error"][0].Team.c_str());
    }
    display.setCursor(x + _quadrantWidth - 80, y + _quadrantHeight - FONT_HEIGHT - 20);
    // Display last updated time    
    struct tm* timeinfo = localtime(&_lastNhlRunTime);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%H:%M", timeinfo);
    display.printString(buffer);
}

void MyDayApplication::renderMarketInfo(Adafruit_GFX& display) {
    std::vector<MarketApi::EquityInfo> equities;
    equities.reserve(_stocksToRetrieve.size());
    int x = display.getCursorX();
    int y = display.getCursorY() - FONT_HEIGHT;
    _lastStockInfoRunTime = time(NULL);
    getMarketInfo(equities);
    for (const auto& equity : equities) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2);
        oss << equity.Name << ": " << equity.Value << " (" << equity.DayChange << ") (" << equity.FiftyTwoWeekChangePercentage << "%)";
        display.printString(oss.str().c_str());
        display.setCursor(x, display.getCursorY() +  FONT_HEIGHT);
    }

    // Display last updated time
    display.setCursor(x + _quadrantWidth - 80, y + _quadrantHeight - FONT_HEIGHT);
    struct tm* timeinfo = localtime(&_lastStockInfoRunTime);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%H:%M", timeinfo);
    display.printString(buffer);
}

void MyDayApplication::renderBlynkInfo(Adafruit_GFX& display) {
    _lastBlynkRunTime = time(NULL);
    int x = display.getCursorX();
    int y = display.getCursorY() - FONT_HEIGHT;
    // Print Google calendar events
    std::vector<GoogleScriptApi::Event> events;
    getGoogleCalendarEvents(events);
    for (const auto& event : events) {
        std::ostringstream oss;
        oss << event._startTime.c_str() << " " << event._summary.c_str();
        display.printString(oss.str().c_str());
        display.setCursor(x, display.getCursorY() + FONT_HEIGHT);
    }
    display.setCursor(x + _quadrantWidth - 80, y + _quadrantHeight - FONT_HEIGHT - 20);
    // Display last updated time    
    struct tm* timeinfo = localtime(&_lastBlynkRunTime);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%H:%M", timeinfo);
    display.printString(buffer);

}

void MyDayApplication::renderGoogleInfo(Adafruit_GFX& display) {
    _lastGoogleTaskRunTime = time(NULL);
    int x = display.getCursorX();
    int y = display.getCursorY() - FONT_HEIGHT;
    std::pair<std::vector<GoogleScriptApi::Task>, std::vector<GoogleScriptApi::StockInfo> > googleInfo;
    getGoogleInfo(googleInfo);
    googleInfo.first.reserve(10);
    display.setCursor(x, FONT_HEIGHT);
    for (const auto& task : googleInfo.first) {
        display.printString(task.title.c_str());
        display.setCursor(x, display.getCursorY() + FONT_HEIGHT);
    }

    display.setCursor(x + _quadrantWidth - 80, y + _quadrantHeight - FONT_HEIGHT);
    // Display last updated time    
    struct tm* timeinfo = localtime(&_lastGoogleTaskRunTime);
    char buffer[20];
    strftime(buffer, sizeof(buffer), "%H:%M", timeinfo);
    display.printString(buffer);
    if(googleInfo.second.size() > 0)
    {
        _stocksToRetrieve = googleInfo.second;
    }
}
