#include <ArduinoJson.h>
#include "MlbApi.h"
#include <map>

#ifndef ARDUINO
#include <algorithm>
#endif
#include <iostream>

void MlbApi::getStandings(IDataRetriever& retriever, std::vector<TeamStanding>& divisionStandings,
    std::vector<WildCardStanding>& wildCardStandings) {
    ArduinoJson::JsonDocument doc;
    std::cout << "Getting: " << _url << std::endl;
    std::string mlbData = retriever.getSportsData(_url);
    std::cout << "Got: " << mlbData << std::endl;
    if(mlbData.empty()) {
        TeamStanding errorTeam;
        errorTeam.Team = "Error retrieving standings";
        errorTeam.Wins = 0;
        errorTeam.Losses = 0;
        errorTeam.GamesBack = 0.0f;
        divisionStandings.push_back(errorTeam);
        return;
    }
    DeserializationError error = deserializeJson(doc, mlbData);

    if (error) {
        TeamStanding errorTeam;
        errorTeam.Team = "Error parsing standings";
        errorTeam.Wins = 0;
        errorTeam.Losses = 0;
        divisionStandings.push_back(errorTeam);
        return;
    }

    for (const JsonObject& team : doc["alEast"].as<JsonArray>()) {
        std::cout << "Adding: " << team["team"] << " " << team["divisionGamesBack"] << std::endl;
        TeamStanding teamStanding{
                team["team"] | "",
                team["wins"] | 0,
                team["losses"] | 0,
                team["divisionGamesBack"] | ""
        };

        if("Blue Jays" == team["team"])
        {
            teamStanding.Team = "Jays";
        }
        divisionStandings.emplace_back(teamStanding);
    }

    for (const JsonObject& team : doc["wcStandings"].as<JsonArray>()){
        WildCardStanding teamStanding{
            team["team"] | "",
            team["gamesPlayed"] | 0,
            team["wcGamesBack"] | ""
        };

        if("Blue Jays" == team["team"])
        {
            teamStanding.Team = "Jays";
        }
        std::cout << teamStanding.Team << " WC GB: " << teamStanding.WildCardGamesBack << std::endl;
        wildCardStandings.emplace_back(teamStanding);
    }

}
