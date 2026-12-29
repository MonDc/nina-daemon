#include <httplib.h>
#include <nlohmann/json.hpp>
#include <qqwing.hpp>
#include "sudoku.hpp"

using json = nlohmann::json;
using namespace qqwing;

static json arrayToGrid(const int* arr) {
    json grid = json::array();
    for (int r = 0; r < 9; r++) {
        json row = json::array();
        for (int c = 0; c < 9; c++) row.push_back(arr[r * 9 + c]);
        grid.push_back(row);
    }
    return grid;
}

int main() {
    httplib::Server svr;

    // [cors] allow cross-origin calls from the frontend and answer preflight OPTIONS
    svr.set_default_headers({
        {"Access-Control-Allow-Origin", "*"},
        {"Access-Control-Allow-Methods", "GET, POST, OPTIONS"},
        {"Access-Control-Allow-Headers", "Content-Type, ngrok-skip-browser-warning"}
    });
    svr.Options(R"(.*)", [](const httplib::Request&, httplib::Response& res) {
        res.status = 204;
    });

    svr.Get("/ping", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(json({{"ok", true}}).dump(), "application/json");
    });

    svr.Post("/new", [](const httplib::Request& req, httplib::Response& res) {
        std::string diff = req.has_param("difficulty") ? req.get_param_value("difficulty") : "medium";

        SudokuBoard::Difficulty target = SudokuBoard::INTERMEDIATE;
        if (diff == "easy") target = SudokuBoard::EASY;
        else if (diff == "hard") target = SudokuBoard::EXPERT;

        SudokuBoard board;
        board.setRecordHistory(true);
        board.setLogHistory(false);

        int attempts = 0;
        do {
            board.generatePuzzle();
            board.solve();
            attempts++;
        } while (board.getDifficulty() != target && attempts < 50);

        json out = {
            {"puzzle", arrayToGrid(board.getPuzzle())},
            {"solution", arrayToGrid(board.getSolution())},
            {"difficulty", diff}
        };
        res.set_content(out.dump(), "application/json");
    });

    svr.Post("/check", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            res.set_content(sudoku::check(body.at("board")).dump(), "application/json");
        } catch (...) {
            res.status = 400;
            res.set_content(json({{"error", "invalid json"}}).dump(), "application/json");
        }
    });

    svr.Post("/hint", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            res.set_content(sudoku::hint(body.at("board"), body.at("solution")).dump(), "application/json");
        } catch (...) {
            res.status = 400;
            res.set_content(json({{"error", "invalid json"}}).dump(), "application/json");
        }
    });



    //LOGGING
    svr.set_logger([](const httplib::Request& req, const httplib::Response& res) {
        std::cout << req.method << " " << req.path << " -> " << res.status << std::endl;
    });

    svr.listen("0.0.0.0", 8081);
    return 0;
}