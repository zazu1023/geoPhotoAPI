#include "db.hpp"
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

Database::Database(const string &connInfo) {
    conn=PQconnectdb(connInfo.c_str());
    if (PQstatus(conn)!=CONNECTION_OK) {
        cerr<<"Connection failed: "<<PQerrorMessage(conn)<<endl;
    }
}

Database::~Database() {
    if (conn) {
        PQfinish(conn);
    }
}

bool Database::isConnected() const {
    return conn && PQstatus(conn)==CONNECTION_OK;
}

bool Database::insertPhoto(const string &title, double lat, double lon) {
    ostringstream query;
    query<<"INSERT INTO photos (title,location) VALUES ( '"
        <<title
        <<"', ST_SetSRID(ST_MakePoint("<<lon<<", "<<lat<<"),4326)::geography);";
    PGresult* res=PQexec(conn,query.str().c_str());
    bool isOk=PQresultStatus(res)==PGRES_COMMAND_OK;
    if (!isOk) {
        cerr<<"Insert failed: "<<PQerrorMessage(conn)<<endl;
    }
    PQclear(res);
    return isOk;
}

vector<Photo> Database::getPhotosInRectangle(double minLat, double minLon, double maxLat, double maxLon) {
    vector<Photo> result;
    ostringstream query;
    query<<"SELECT id, title, "
    <<"ST_Y (location::geometry) AS lat, ST_X(location::geometry) AS lon "
    <<"FROM photos WHERE location::geometry && ST_MakeEnvelope("
    <<minLon<<", "<<minLat<<", "<<maxLon<<", "<<maxLat<<", 4326);";
    PGresult* res=PQexec(conn, query.str().c_str());
    bool isOk=PQresultStatus(res)==PGRES_TUPLES_OK;
    if (!isOk) {
        cerr<<"Bounding box query failed: "<<PQerrorMessage(conn)<<endl;
        PQclear(res);
        return result;
    }
    int rows=PQntuples(res);
    for (int i=0;i<rows;i++) {
        Photo p;
        p.id=stoi(PQgetvalue(res,i,0));
        p.title=PQgetvalue(res,i,1);
        p.lat=stod(PQgetvalue(res,i,2));
        p.lon=stod(PQgetvalue(res,i,3));
        result.push_back(p);
    }
    PQclear(res);
    return result;
}

vector<Photo> Database::getNearbyPhotos(double lat, double lon, double radiusMeters) {
    vector<Photo> result;
    ostringstream query;
    query<<"SELECT id, title, "
        <<"ST_Y(location::geometry) AS lat, "
        <<"ST_X(location::geometry) AS lon, "
        <<"ST_Distance(location, ST_SetSRID(ST_MakePoint("<<lon<<", "<<lat
        <<"),4326)::geography) AS distance_m "
        <<"FROM photos WHERE ST_DWithin(location, "
        <<"ST_SetSRID(ST_MakePoint("<<lon<<", "<<lat<<"),4326)::geography, "
        <<radiusMeters<<") ORDER BY distance_m ASC LIMIT 20;";
    PGresult* res=PQexec(conn,query.str().c_str());
    bool isOk=PQresultStatus(res)==PGRES_TUPLES_OK;
    if (!isOk) {
        cerr<<"Nearby query failed: "<<PQerrorMessage(conn)<<endl;
        PQclear(res);
        return result;
    }
    int rows=PQntuples(res);
    for (int i=0;i<rows;i++) {
        Photo p;
        p.id=stoi(PQgetvalue(res,i,0));
        p.title=PQgetvalue(res,i,1);
        p.lat=stod(PQgetvalue(res,i,2));
        p.lon=stod(PQgetvalue(res,i,3));
        p.distanceMeters=stod(PQgetvalue(res,i,4));
        result.push_back(p);
    }
    PQclear(res);
    return result;
}
