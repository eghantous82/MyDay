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
        float GamesBack;
        float WildCardGamesBack;
    };

    MlbApi(const std::string& url = "") : _url(url) {}

    void getStandings(IDataRetriever& retriever,
        std::vector<TeamStanding>& divisionStandings);

private:    
    std::string _url;
};