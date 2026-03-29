#include "crow/app.h"
#include "crow/http_response.h"
#include "crow/json.h"
#include "db.hpp"
#include <string>
#include <cstdlib>

int main() {
    Database db("host=localhost port=5432 dbname=geophotos user=postgres password=postgres");

    crow::SimpleApp app;

    CROW_ROUTE(app, "/health")
    ([&db]() {
        return db.isConnected() ? crow::response(200, "OK") : crow::response(500, "DB error");
    });

    // POST /photos
    // body JSON:
    // {
    //   "title": "Wawel",
    //   "lat": 50.054,
    //   "lon": 19.936
    // }
    CROW_ROUTE(app, "/photos").methods(crow::HTTPMethod::POST)
    ([&db](const crow::request& req) {
        auto body = crow::json::load(req.body);
        if (!body) {
            return crow::response(400, "Invalid JSON");
        }

        if (!body.has("title") || !body.has("lat") || !body.has("lon")) {
            return crow::response(400, "Missing title, lat or lon");
        }

        std::string title = std::string(body["title"].s());
        double lat = body["lat"].d();
        double lon = body["lon"].d();

        bool ok = db.insertPhoto(title, lat, lon);
        if (!ok) {
            return crow::response(500, "Failed to insert photo");
        }

        crow::json::wvalue result;
        result["message"] = "Photo created";
        return crow::response(201, result);
    });

    // GET /photos?minLat=...&minLon=...&maxLat=...&maxLon=...
    CROW_ROUTE(app, "/photos").methods(crow::HTTPMethod::GET)
    ([&db](const crow::request& req) {
        auto minLatStr = req.url_params.get("minLat");
        auto minLonStr = req.url_params.get("minLon");
        auto maxLatStr = req.url_params.get("maxLat");
        auto maxLonStr = req.url_params.get("maxLon");

        if (!minLatStr || !minLonStr || !maxLatStr || !maxLonStr) {
            return crow::response(400, "Missing bounding box params");
        }

        double minLat = std::stod(minLatStr);
        double minLon = std::stod(minLonStr);
        double maxLat = std::stod(maxLatStr);
        double maxLon = std::stod(maxLonStr);

        auto photos = db.getPhotosInRectangle(minLat, minLon, maxLat, maxLon);

        crow::json::wvalue result;
        result["count"] = static_cast<int>(photos.size());

        for (size_t i = 0; i < photos.size(); ++i) {
            crow::json::wvalue item;
            item["id"] = photos[i].id;
            item["title"] = photos[i].title;
            item["lat"] = photos[i].lat;
            item["lon"] = photos[i].lon;
            result["photos"][i] = std::move(item);
        }

        return crow::response(200, result);
    });

    // GET /photos/nearby?lat=...&lon=...&radius=...
    CROW_ROUTE(app, "/photos/nearby").methods(crow::HTTPMethod::GET)
    ([&db](const crow::request& req) {
        auto latStr = req.url_params.get("lat");
        auto lonStr = req.url_params.get("lon");
        auto radiusStr = req.url_params.get("radius");

        if (!latStr || !lonStr || !radiusStr) {
            return crow::response(400, "Missing lat, lon or radius");
        }

        double lat = std::stod(latStr);
        double lon = std::stod(lonStr);
        double radius = std::stod(radiusStr);

        auto photos = db.getNearbyPhotos(lat, lon, radius);

        crow::json::wvalue result;
        result["count"] = static_cast<int>(photos.size());

        for (size_t i = 0; i < photos.size(); ++i) {
            crow::json::wvalue item;
            item["id"] = photos[i].id;
            item["title"] = photos[i].title;
            item["lat"] = photos[i].lat;
            item["lon"] = photos[i].lon;
            result["photos"][i] = std::move(item);
        }

        return crow::response(200, result);
    });

    app.port(18080).multithreaded().run();
}