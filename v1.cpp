#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;
using pii = pair<int, int>;

enum Color { NONE, WHITE, BLACK };

// ---------------- Piece Class ---------------- //
class Piece {
public:
    char type;
    Color color;
    Piece(char t = '.', Color c = NONE) : type(t), color(c) {}
    bool isEmpty() const { return type == '.'; }
    char displayChar() const { return (color == WHITE) ? type : tolower(type); }
};

// ---------------- Board Class ---------------- //
class Board {
public:
    vector<vector<Piece>> board;
    Color turn;
    Board() : board(8, vector<Piece>(8)), turn(WHITE) { initBoard(); }
    void initBoard() {
        string pieces = "RNBQKBNR";
        for (int i = 0; i < 8; i++) {
            board[1][i] = Piece('P', WHITE);
            board[6][i] = Piece('P', BLACK);
        }
        for (int i = 0; i < 8; i++) {
            board[0][i] = Piece(pieces[i], WHITE);
            board[7][i] = Piece(pieces[i], BLACK);
        }
        for (int i = 2; i <= 5; i++)
            for (int j = 0; j < 8; j++)
                board[i][j] = Piece();
    }
    void display() {
        cout << "\n";
        for (int i = 7; i >= 0; i--) {
            cout << i + 1 << " ";
            for (int j = 0; j < 8; j++)
                cout << board[i][j].displayChar() << ' ';
            cout << "\n";
        }
        cout << "  a b c d e f g h\n";
    }
    bool inBounds(int x, int y) { return x >= 0 && x < 8 && y >= 0 && y < 8; }

    // ---------------- Move Generation ---------------- //
    vector<pii> getMoves(pii pos) {
        vector<pii> moves;
        Piece p = board[pos.first][pos.second];
        if (p.isEmpty())
            return moves;
        int x = pos.first, y = pos.second;
        Color enemy = (p.color == WHITE) ? BLACK : WHITE;
        if (p.type == 'P') {
            int dir = (p.color == WHITE) ? 1 : -1;
            int start_rank = (p.color == WHITE) ? 1 : 6;
            if (inBounds(x + dir, y) && board[x + dir][y].isEmpty()) {
                moves.push_back({ x + dir, y });
                if (x == start_rank && board[x + 2 * dir][y].isEmpty())
                    moves.push_back({ x + 2 * dir, y });
            }
            if (inBounds(x + dir, y + 1) && board[x + dir][y + 1].color == enemy)
                moves.push_back({ x + dir, y + 1 });
            if (inBounds(x + dir, y - 1) && board[x + dir][y - 1].color == enemy)
                moves.push_back({ x + dir, y - 1 });
        }
        else if (p.type == 'N') {
            int dx[] = { 1, 2, 2, 1, -1, -2, -2, -1 };
            int dy[] = { 2, 1, -1, -2, -2, -1, 1, 2 };
            for (int i = 0; i < 8; i++) {
                int nx = x + dx[i], ny = y + dy[i];
                if (inBounds(nx, ny) && board[nx][ny].color != p.color)
                    moves.push_back({ nx, ny });
            }
        }
        else if (p.type == 'B' || p.type == 'R' || p.type == 'Q') {
            vector<pii> dirs;
            if (p.type == 'B' || p.type == 'Q') {
                dirs.push_back({ 1, 1 });
                dirs.push_back({ 1, -1 });
                dirs.push_back({ -1, 1 });
                dirs.push_back({ -1, -1 });
            }
            if (p.type == 'R' || p.type == 'Q') {
                dirs.push_back({ 1, 0 });
                dirs.push_back({ -1, 0 });
                dirs.push_back({ 0, 1 });
                dirs.push_back({ 0, -1 });
            }
            for (auto d : dirs) {
                int dx = d.first, dy = d.second;
                int nx = x + dx, ny = y + dy;
                while (inBounds(nx, ny)) {
                    if (board[nx][ny].isEmpty())
                        moves.push_back({ nx, ny });
                    else {
                        if (board[nx][ny].color != p.color)
                            moves.push_back({ nx, ny });
                        break;
                    }
                    nx += dx;
                    ny += dy;
                }
            }
        }
        else if (p.type == 'K') {
            for (int dx = -1; dx <= 1; dx++)
                for (int dy = -1; dy <= 1; dy++) {
                    if (dx == 0 && dy == 0)
                        continue;
                    int nx = x + dx, ny = y + dy;
                    if (inBounds(nx, ny) && board[nx][ny].color != p.color)
                        moves.push_back({ nx, ny });
                }
        }

        return moves;
    }

    // ---------------- Check & Checkmate ---------------- //
    pii findKing(Color c) {
        for (int i = 0; i < 8; i++)
            for (int j = 0; j < 8; j++)
                if (board[i][j].type == 'K' && board[i][j].color == c)
                    return { i, j };
        return { -1, -1 };
    }
    bool isInCheck(Color c) {
        pii kingPos = findKing(c);
        for (int i = 0; i < 8; i++)
            for (int j = 0; j < 8; j++)
                if (board[i][j].color != c && !board[i][j].isEmpty()) {
                    vector<pii> moves = getMoves({ i, j });
                    for (auto m : moves)
                        if (m == kingPos)
                            return true;
                }
        return false;
    }
    bool isCheckmate(Color c) {
        if (!isInCheck(c))
            return false;
        for (int i = 0; i < 8; i++)
            for (int j = 0; j < 8; j++)
                if (board[i][j].color == c) {
                    vector<pii> moves = getMoves({ i, j });
                    for (auto to : moves) {
                        Piece moving = board[i][j];
                        Piece captured = board[to.first][to.second];
                        board[to.first][to.second] = moving;
                        board[i][j] = Piece();
                        bool stillCheck = isInCheck(c);
                        board[i][j] = moving;
                        board[to.first][to.second] = captured;
                        if (!stillCheck)
                            return false;
                    }
                }
        return true;
    }
    bool isStalemate(Color c) {
        if (isInCheck(c))
            return false;
        for (int i = 0; i < 8; i++)
            for (int j = 0; j < 8; j++)
                if (board[i][j].color == c) {
                    vector<pii> moves = getMoves({ i, j });
                    for (auto to : moves) {
                        Piece moving = board[i][j];
                        Piece captured = board[to.first][to.second];
                        board[to.first][to.second] = moving;
                        board[i][j] = Piece();
                        bool stillCheck = isInCheck(c);
                        board[i][j] = moving;
                        board[to.first][to.second] = captured;
                        if (!stillCheck)
                            return false;
                    }
                }
        return true;
    }

    // ---------------- Make Move ---------------- //
    bool makeMove(pii from, pii to) {
        Piece p = board[from.first][from.second];
        if (p.isEmpty() || p.color != turn)
            return false;
        vector<pii> moves = getMoves(from);
        if (find(moves.begin(), moves.end(), to) == moves.end())
            return false;
        Piece target = board[to.first][to.second];
        board[to.first][to.second] = p;
        board[from.first][from.second] = Piece();
        if (isInCheck(p.color)) {
            board[from.first][from.second] = p;
            board[to.first][to.second] = target;
            return false;
        }

        if (p.type == 'P' && (to.first == 0 || to.first == 7))
            board[to.first][to.second] = Piece('Q', p.color);

        turn = (turn == WHITE) ? BLACK : WHITE;
        return true;
    }
};

// ---------------- Main ---------------- //
int main() {
    Board chess;
    chess.display();
    while (true) {
        string f, t;
        cout << ((chess.turn == WHITE) ? "White" : "Black")
            << " move (source, destination): ";
        if (!(cin >> f >> t))
            break;
        if (f == "e" || t == "e") {
            cout << "Exiting game...\n";
            break;
        }
        if (f.length() != 2 || t.length() != 2) {
            cout << "Invalid input!\n";
            continue;
        }
        int fx = tolower(f[0]) - 'a';
        int fy = f[1] - '1';
        int tx = tolower(t[0]) - 'a';
        int ty = t[1] - '1';

        if (!chess.inBounds(fx, fy) || !chess.inBounds(tx, ty)) {
            cout << "Out of bounds!\n";
            continue;
        }
        if (!chess.makeMove({ fy, fx }, { ty, tx })) {
            cout << "Invalid move!\n";
            continue;
        }
        chess.display();
        if (chess.isCheckmate(chess.turn)) {
            cout << ((chess.turn == WHITE) ? "Black" : "White")
                << " wins by checkmate!\n";
            break;
        }
        if (chess.isStalemate(chess.turn)) {
            cout << "Stalemate!\n";
            break;
        }
        if (chess.isInCheck(chess.turn)) {
            cout << "--- CHECK! ---\n";
        }
    }
    return 0;
}
