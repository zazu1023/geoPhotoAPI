#ifndef DB_HPP
#define DB_HPP

#include <libpq-fe.h>
#include <string>
#include <vector>
using namespace std;

struct Photo {
    int id;
    string title;
    double distanceMeters=0.0;
    double lat;//szerokosc
    double lon;//dlugosc
};

class Database {
private:
    PGconn* conn;
public:
    explicit Database(const string& connInfo);
    ~Database();
    bool isConnected() const;
    bool insertPhoto(const string& title, double lat,double lon);
    vector<Photo> getPhotosInRectangle(
        double minLat,
        double minLon,
        double maxLat,
        double maxLon
        );
    vector<Photo> getNearbyPhotos(
        double lat,
        double lon,
        double radiusMeters
        );
};
#endif