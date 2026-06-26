#pragma once
#include <ArduinoJson.h>
#include <vector>

#include "IDataRetriever.h"

class MlbApi {
public:
    struct TeamStanding {
        std::string Team;
        int Wins;
        int Losses;
        std::string GamesBack;
    };

    struct WildCardStanding {
        std::string Team;
        int GamesPlayed;
        std::string WildCardGamesBack;
    };

    MlbApi(const std::string& url = "") : _url(url) {}

    void getStandings(IDataRetriever& retriever,
        std::vector<TeamStanding>& divisionStandings, std::vector<WildCardStanding>& wildCardStandings);

private:    
    std::string _url;
};