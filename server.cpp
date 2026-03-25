#include <fstream>
#include <sstream>
#include <iostream>
#include <sqlite3.h>
#include "httplib.h"
#include <nlohmann/json.hpp>

using namespace httplib;
using json = nlohmann::json;
using namespace std;

sqlite3* DB;

void initDB() {
    const char* sql =
        "CREATE TABLE IF NOT EXISTS pgs ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT,"
        "city TEXT,"
        "rent INTEGER,"
        "image TEXT,"
        "video TEXT);";

    char* errMsg = nullptr;

    if (sqlite3_exec(DB, sql, 0, 0, &errMsg) != SQLITE_OK) {
        cout << "Database Error: " << errMsg << endl;
        sqlite3_free(errMsg);
    }
}

int main() {

    if (sqlite3_open("database.db", &DB)) {
        cout << "Cannot open database!" << endl;
        return 1;
    }

    initDB();

    Server svr;

    // Serve media folder
    svr.set_mount_point("/media", "./media");

    // Serve index.html manually
    svr.Get("/", [](const Request&, Response& res) {
        ifstream file("index.html");
        stringstream buffer;
        buffer << file.rdbuf();
        res.set_content(buffer.str(), "text/html");
    });

    // ==========================
    // ADD PG (SAFE VERSION)
    // ==========================
    svr.Post("/add", [](const Request& req, Response& res) {

        try {
            json data = json::parse(req.body);

            const char* sql =
    "INSERT INTO pgs (name, city, rent, image, video, total_rooms, occupied_rooms) VALUES (?, ?, ?, ?, ?, ?, ?);";

            sqlite3_stmt* stmt;

            if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) == SQLITE_OK) {

                sqlite3_bind_text(stmt, 1, data["name"].get<string>().c_str(), -1, SQLITE_TRANSIENT);
                sqlite3_bind_text(stmt, 2, data["city"].get<string>().c_str(), -1, SQLITE_TRANSIENT);
                sqlite3_bind_int(stmt, 3, data["rent"]);
                sqlite3_bind_text(stmt, 4, data["image"].get<string>().c_str(), -1, SQLITE_TRANSIENT);
                sqlite3_bind_text(stmt, 5, data["video"].get<string>().c_str(), -1, SQLITE_TRANSIENT);
                sqlite3_bind_int(stmt, 6, data["total_rooms"]);
                sqlite3_bind_int(stmt, 7, data["occupied_rooms"]);

                if (sqlite3_step(stmt) == SQLITE_DONE) {
                    res.set_content("PG Added Successfully", "text/plain");
                } else {
                    res.status = 500;
                    res.set_content("Insert Failed", "text/plain");
                }

                sqlite3_finalize(stmt);
            } else {
                res.status = 500;
                res.set_content("Prepare Failed", "text/plain");
            }
        }
        catch (...) {
            res.status = 500;
            res.set_content("Server Error", "text/plain");
        }
    });

    // ==========================
    // GET ALL PGs
    // ==========================
    svr.Get("/pgs", [](const Request&, Response& res) {

        json result = json::array();
        sqlite3_stmt* stmt;

        const char* sql = "SELECT * FROM pgs;";

        if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) == SQLITE_OK) {

            while (sqlite3_step(stmt) == SQLITE_ROW) {

                json pg;
                pg["id"]    = sqlite3_column_int(stmt, 0);
                pg["name"]  = (const char*)sqlite3_column_text(stmt, 1);
                pg["city"]  = (const char*)sqlite3_column_text(stmt, 2);
                pg["rent"]  = sqlite3_column_int(stmt, 3);
                pg["image"] = (const char*)sqlite3_column_text(stmt, 4);
                pg["video"] = (const char*)sqlite3_column_text(stmt, 5);
                pg["total_rooms"] = sqlite3_column_int(stmt, 6);
                pg["occupied_rooms"] = sqlite3_column_int(stmt, 7);
                
                result.push_back(pg);
            }

            sqlite3_finalize(stmt);
        }

        res.set_content(result.dump(), "application/json");
    });

    cout << "🚀 Server running at http://localhost:8080/\n";

    svr.listen("0.0.0.0", 8080);

    sqlite3_close(DB);
}