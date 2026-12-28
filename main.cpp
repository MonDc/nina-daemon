#include <httplib.h>
#include <nlohmann/json.hpp>
#include <qqwing.hpp>

using json = nlohmann::json;
using namespace qqwing;

static json arrayToGrid(const int* arr) {
    json grid = json::array();
    for (int r = 0; r < 9; r++) {
        json row = json::array();
        for (int c = 0; c < 9; c++) {
            row.push_back(arr[r * 9 + c]);
        }
        grid.push_back(row);
    }
    return grid;
}

int main() {
    httplib::Server svr;

    svr.Get("/ping", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(json({{"ok", true}}).dump(), "application/json");
    });

    svr.Post("/new", [](const httplib::Request& req, httplib::Response& res) {
        std::string diff = "medium";
        if (req.has_param("difficulty")) diff = req.get_param_value("difficulty");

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

    svr.listen("0.0.0.0", 8080);
    return 0;
}