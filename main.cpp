#include <httplib.h>
#include <nlohmann/json.hpp>
#include <qqwing/qqwing.hpp>

using json = nlohmann::json;

static json boardToJson(const qqwing::SudokuBoard& b) {
    json arr = json::array();
    for (int r = 0; r < 9; r++) {
        json row = json::array();
        for (int c = 0; c < 9; c++) row.push_back(b.getValue(r + 1, c + 1));
        arr.push_back(row);
    }
    return arr;
}

int main() {
    httplib::Server svr;

    svr.Get("/ping", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(json({{"ok", true}}).dump(), "application/json");
    });

    svr.Post("/new", [](const httplib::Request& req, httplib::Response& res) {
        std::string diff = "medium";
        if (req.has_param("difficulty")) diff = req.get_param_value("difficulty");

        qqwing::SudokuBoard board;
        qqwing::SudokuGenerator gen;
        gen.setRecordHistory(false);
        gen.setPrintStyle(false);

        qqwing::Difficulty target = qqwing::Difficulty::INTERMEDIATE;
        if (diff == "easy") target = qqwing::Difficulty::EASY;
        else if (diff == "hard") target = qqwing::Difficulty::EXPERT;

        int attempts = 0;
        do {
            gen.generate();
            attempts++;
        } while (gen.getDifficulty() != target && attempts < 20);

        const qqwing::SudokuBoard& puzzle = gen.getBoard();
        const qqwing::SudokuBoard& solution = gen.getSolution();

        json out = {
            {"puzzle", boardToJson(puzzle)},
            {"solution", boardToJson(solution)},
            {"difficulty", diff}
        };
        res.set_content(out.dump(), "application/json");
    });

    svr.listen("0.0.0.0", 8080);
    return 0;
}