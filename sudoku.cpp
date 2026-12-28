#include "sudoku.hpp"

using namespace sudoku;

static bool conflictsAt(const json& b, int r, int c, int v) {
    for (int i = 0; i < 9; i++) {
        if (i != c && b[r][i] == v) return true;
        if (i != r && b[i][c] == v) return true;
    }
    int br = (r / 3) * 3, bc = (c / 3) * 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            int rr = br + i, cc = bc + j;
            if ((rr != r || cc != c) && b[rr][cc] == v) return true;
        }
    return false;
}

json sudoku::check(const json& board) {
    json conflicts = json::array();
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++) {
            int v = board[r][c];
            if (v != 0 && conflictsAt(board, r, c, v))
                conflicts.push_back({r, c});
        }
    return {
        {"valid", conflicts.empty()},
        {"conflicts", conflicts}
    };
}

json sudoku::hint(const json& board, const json& solution) {
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++)
            if (board[r][c] == 0)
                return {{"r", r}, {"c", c}, {"value", solution[r][c]}};
    return {{"hint", nullptr}};
}