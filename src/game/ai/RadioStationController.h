#ifndef WCH_AI_RADIO_STATION_CONTROLLER_H
#define WCH_AI_RADIO_STATION_CONTROLLER_H

class DataStream;

namespace Structs {
struct RadioStation {
    void Read(DataStream& stream) __attribute__((weak));

    int jingleCount;
    int* jingles;
    int songCount;
    int* songs;
    int unknown16;
};
}

class RadioStationController {
public:
    RadioStationController();
    ~RadioStationController();
    int selectRandomAd();
    int selectRandomSong(int station);
    int selectRandomJingle(int station);

private:
#if defined(__APPLE__)
#define WCH_RADIO_QUEUE_HELPERS 1
    void resetSongs(int station);
    void resetJingles(int station);
    void resetAds();
#endif
    struct StationQueue {
        int* songs;
        int songsRemaining;
        int* jingles;
        int jinglesRemaining;
    };
    int unknown0;
    int* availableAds;
    int* ads;
    int adsRemaining;
    int adCount;
    StationQueue** queues;
    Structs::RadioStation** stations;

public:
    int stationCount;
};
#endif
