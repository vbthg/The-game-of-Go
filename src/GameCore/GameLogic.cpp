// src/GameLogic.cpp
#include "GameLogic.h"
#include <vector>
#include <iostream>
#include <algorithm> // For std::fill
#include <fstream>
#include <queue>

// 4 directions (up, down, left, right)
const int DX[] = {0, 0, 1, -1};
const int DY[] = {1, -1, 0, 0};

GameLogic::GameLogic(int size) : m_boardSize(size)
{
    // Resize vectors based on passed size
    m_board.resize(m_boardSize, std::vector<StoneType>(m_boardSize, StoneType::Empty));
    m_previousBoard.resize(m_boardSize, std::vector<StoneType>(m_boardSize, StoneType::Empty));
    newGame();
}

void GameLogic::newGame()
{
    for (auto& row : m_board)
        std::fill(row.begin(), row.end(), StoneType::Empty);

    for (auto& row : m_previousBoard)
        std::fill(row.begin(), row.end(), StoneType::Empty);

    m_isBlacksTurn = true;
    m_koPosition = {-1, -1};
    m_lastPlayerPassed = false;

    // Clear stacks on new game
    while (!m_undoStack.empty()) m_undoStack.pop();
    while (!m_redoStack.empty()) m_redoStack.pop();
}

// --- NEW: Snapshot Implementation ---
GameStateSnapshot GameLogic::createSnapshot() const {
    return { m_board, m_isBlacksTurn, m_koPosition, m_lastPlayerPassed };
}

void GameLogic::restoreState(const GameStateSnapshot& state) {
    m_board = state.board;
    m_isBlacksTurn = state.isBlacksTurn;
    m_koPosition = state.koPosition;
    m_lastPlayerPassed = state.lastPlayerPassed;
}

void GameLogic::undo() {
    if (m_undoStack.empty()) return;

    // 1. Save CURRENT state to Redo stack
    m_redoStack.push(createSnapshot());

    // 2. Restore PREVIOUS state from Undo stack
    GameStateSnapshot prevState = m_undoStack.top();
    m_undoStack.pop();

    // 3. Apply restoration
    restoreState(prevState);
}

void GameLogic::redo() {
    if (m_redoStack.empty()) return;

    // 1. Save CURRENT state to Undo stack
    m_undoStack.push(createSnapshot());

    // 2. Restore FUTURE state from Redo stack
    GameStateSnapshot nextState = m_redoStack.top();
    m_redoStack.pop();

    // 3. Apply restoration
    restoreState(nextState);
}

bool GameLogic::canUndo() const { return !m_undoStack.empty(); }
bool GameLogic::canRedo() const { return !m_redoStack.empty(); }
// ------------------------------------

// --- CORE LOGIC (DFS) ---
int GameLogic::findGroupLiberties(int x, int y, StoneType player,
                                  std::vector<std::vector<bool>>& visited_stones,
                                  std::vector<std::pair<int, int>>& group,
                                  std::vector<std::vector<bool>>& visited_liberties)
{
    if (x < 0 || x >= m_boardSize || y < 0 || y >= m_boardSize) return 0;
    if (visited_stones[y][x]) return 0;

    if (m_board[y][x] == StoneType::Empty)
    {
        if (!visited_liberties[y][x])
        {
            visited_liberties[y][x] = true;
            return 1;
        }
        return 0;
    }

    if (m_board[y][x] != player) return 0;

    visited_stones[y][x] = true;
    group.push_back({x, y});

    int totalLibs = 0;
    for (int i = 0; i < 4; ++i)
    {
        totalLibs += findGroupLiberties(x + DX[i], y + DY[i], player, visited_stones, group, visited_liberties);
    }
    return totalLibs;
}

void GameLogic::removeGroup(const std::vector<std::pair<int, int>>& group)
{
    for (const auto& stone : group)
    {
        m_board[stone.second][stone.first] = StoneType::Empty;
    }
}

// --- HELPER FUNCTIONS ---
bool GameLogic::isSuicide(int x, int y, StoneType player)
{
    // 1. Check own group liberties
    std::vector<std::vector<bool>> visited_stones_us(m_boardSize, std::vector<bool>(m_boardSize, false));
    std::vector<std::vector<bool>> visited_liberties_us(m_boardSize, std::vector<bool>(m_boardSize, false));
    std::vector<std::pair<int, int>> group_us;

    int myLibs = findGroupLiberties(x, y, player, visited_stones_us, group_us, visited_liberties_us);

    // 2. Check surrounding opponent groups
    bool capturedOpponent = false;
    StoneType opponent = (player == StoneType::Black) ? StoneType::White : StoneType::Black;

    std::vector<std::vector<bool>> visited_stones_opponent(m_boardSize, std::vector<bool>(m_boardSize, false));

    for (int i = 0; i < 4; ++i)
    {
        int nx = x + DX[i];
        int ny = y + DY[i];
        if (nx < 0 || nx >= m_boardSize || ny < 0 || ny >= m_boardSize) continue;

        if (m_board[ny][nx] == opponent)
        {
            std::vector<std::vector<bool>> visited_liberties_opponent(m_boardSize, std::vector<bool>(m_boardSize, false));
            std::vector<std::pair<int, int>> group_opponent;

            int oppLibs = findGroupLiberties(nx, ny, opponent, visited_stones_opponent, group_opponent, visited_liberties_opponent);

            if (oppLibs == 0)
            {
                capturedOpponent = true;
                break;
            }
        }
    }

    return (myLibs == 0 && !capturedOpponent);
}

std::vector<std::pair<int, int>> GameLogic::checkAndRemoveCaptures(int placedX, int placedY, StoneType player)
{
    std::vector<std::pair<int, int>> totalCaptured;
    StoneType opponent = (player == StoneType::Black) ? StoneType::White : StoneType::Black;
    std::vector<std::vector<bool>> visited_stones_opponent(m_boardSize, std::vector<bool>(m_boardSize, false));

    for (int i = 0; i < 4; ++i)
    {
        int nx = placedX + DX[i];
        int ny = placedY + DY[i];
        if (nx < 0 || nx >= m_boardSize || ny < 0 || ny >= m_boardSize) continue;

        if (m_board[ny][nx] == opponent)
        {
            std::vector<std::vector<bool>> visited_liberties_opponent(m_boardSize, std::vector<bool>(m_boardSize, false));
            std::vector<std::pair<int, int>> group_opponent;

            int oppLibs = findGroupLiberties(nx, ny, opponent, visited_stones_opponent, group_opponent, visited_liberties_opponent);

            if (oppLibs == 0)
            {
                removeGroup(group_opponent);
                totalCaptured.insert(totalCaptured.end(), group_opponent.begin(), group_opponent.end());
            }
        }
    }
    return totalCaptured;
}

bool GameLogic::isKo(int x, int y)
{
    return (m_koPosition.first == x && m_koPosition.second == y);
}

// --- MAIN MOVE FUNCTION ---
MoveResult GameLogic::attemptMove(int x, int y)
{
    MoveResult result;
    result.success = false;
    result.gameEnded = false;

    // 0. Basic checks
    if (x < 0 || x >= m_boardSize || y < 0 || y >= m_boardSize || m_board[y][x] != StoneType::Empty)
    {
        result.message = "Invalid position or occupied.";
        return result;
    }

    StoneType currentPlayer = m_isBlacksTurn ? StoneType::Black : StoneType::White;

    // 1. Check Ko
    if (isKo(x, y))
    {
        result.message = "Invalid: Ko rule violation.";
        return result;
    }

    // --- NEW: SAVE STATE BEFORE MODIFICATION ---
    m_undoStack.push(createSnapshot());
    while (!m_redoStack.empty()) m_redoStack.pop(); // Clear redo history on new move
    // -------------------------------------------

    // 2. Make "Fake" Move
    m_board[y][x] = currentPlayer;

    // 3. Check Suicide
    if (isSuicide(x, y, currentPlayer))
    {
        m_board[y][x] = StoneType::Empty; // Undo
        m_undoStack.pop(); // Revert snapshot stack as move failed
        result.message = "Invalid: Suicide.";
        return result;
    }

    // 4. Calculate Captures (Official)
    result.capturedStones = checkAndRemoveCaptures(x, y, currentPlayer);

    // 5. Update Ko
    if (result.capturedStones.size() == 1)
    {
        m_koPosition = result.capturedStones[0];
    }
    else
    {
        m_koPosition = {-1, -1};
    }

    // 6. Finalize
    m_lastPlayerPassed = false;
    m_isBlacksTurn = !m_isBlacksTurn;
    result.success = true;
    result.message = "OK";
    return result;
}

// --- PASS FUNCTION ---
MoveResult GameLogic::attemptPass()
{
    // --- NEW: SAVE STATE BEFORE MODIFICATION ---
    m_undoStack.push(createSnapshot());
    while (!m_redoStack.empty()) m_redoStack.pop();
    // -------------------------------------------

    MoveResult result;
    result.success = true;
    result.capturedStones.clear();

    if (m_lastPlayerPassed)
    {
        // Previous player passed, now current player passes -> GAME OVER
        result.message = "Both players passed. Game Over.";
        result.gameEnded = true;
    }
    else
    {
        // First player to pass
        result.message = "Player passed.";
        result.gameEnded = false;
    }

    m_lastPlayerPassed = true; // Set flag for next turn
    m_isBlacksTurn = !m_isBlacksTurn; // Switch turn
    return result;
}

// --- GETTERS ---
StoneType GameLogic::getStoneAt(int x, int y) const
{
    if (x < 0 || x >= m_boardSize || y < 0 || y >= m_boardSize)
        return StoneType::Empty;
    return m_board[y][x];
}

bool GameLogic::isBlacksTurn() const
{
    return m_isBlacksTurn;
}

bool GameLogic::saveToFile(const std::string& filePath, const SaveInfo& info, float timeBlack, float timeWhite) const
{
    std::ofstream file(filePath);
    if (!file.is_open()) return false;

    // Dòng 1: Metadata
    file << info.userTitle << "|" << info.timestamp << "|" << info.boardSize << "|"
         << info.modeStr << "|" << info.status << "\n";

    // Dòng 2: Game Data + Thời gian
    // [THÊM] timeBlack và timeWhite vào cuối dòng
    file << m_boardSize << " " << (m_isBlacksTurn ? 1 : 0) << " "
         << m_koPosition.first << " " << m_koPosition.second << " "
         << (m_lastPlayerPassed ? 1 : 0) << " "
         << timeBlack << " " << timeWhite << "\n";

    // Ghi bàn cờ (Giữ nguyên)
    for (const auto& row : m_board) {
        for (const auto& stone : row) {
            int val = 0;
            if (stone == StoneType::Black) val = 1;
            else if (stone == StoneType::White) val = 2;
            file << val << " ";
        }
        file << "\n";
    }
    file.close();
    return true;
}

// --- ĐỌC FILE ---
bool GameLogic::loadFromFile(const std::string& filePath, float& timeBlack, float& timeWhite)
{
    std::ifstream file(filePath);
    if (!file.is_open()) return false;

    std::string headerLine;
    std::getline(file, headerLine); // Bỏ qua dòng metadata

    int size, turn, koX, koY, pass;

    // [SỬA] Đọc thêm timeBlack và timeWhite
    // Lưu ý: File save cũ (chưa có time) sẽ bị lỗi ở dòng này -> Cần xóa file save cũ đi
    if (!(file >> size >> turn >> koX >> koY >> pass >> timeBlack >> timeWhite)) {
        return false;
    }

    // ... (Phần cập nhật bàn cờ bên dưới giữ nguyên) ...
    if (size != m_boardSize) {
        m_boardSize = size;
        m_board.assign(size, std::vector<StoneType>(size, StoneType::Empty));
        m_previousBoard.assign(size, std::vector<StoneType>(size, StoneType::Empty));
    }

    m_isBlacksTurn = (turn == 1);
    m_koPosition = {koX, koY};
    m_lastPlayerPassed = (pass == 1);

    for (int y = 0; y < m_boardSize; ++y) {
        for (int x = 0; x < m_boardSize; ++x) {
            int val;
            file >> val;
            if (val == 1) m_board[y][x] = StoneType::Black;
            else if (val == 2) m_board[y][x] = StoneType::White;
            else m_board[y][x] = StoneType::Empty;
        }
    }

    while(!m_undoStack.empty()) m_undoStack.pop();
    while(!m_redoStack.empty()) m_redoStack.pop();

    return true;
}

const std::vector<std::vector<StoneType>>& GameLogic::getBoard() const
{
    return m_board;
}

// HÀM TÍNH LÃNH THỔ (Flood Fill Algorithm)
std::vector<std::vector<TerritoryOwner>> GameLogic::calculateTerritory()
{
    // 1. Khởi tạo bản đồ lãnh thổ (mặc định là None)
    std::vector<std::vector<TerritoryOwner>> territory(m_boardSize, std::vector<TerritoryOwner>(m_boardSize, TerritoryOwner::None));

    // Mảng đánh dấu các ô đã kiểm tra
    std::vector<std::vector<bool>> visited(m_boardSize, std::vector<bool>(m_boardSize, false));

    // 2. Duyệt qua từng ô trên bàn cờ
    for (int y = 0; y < m_boardSize; ++y) {
        for (int x = 0; x < m_boardSize; ++x) {

            // Chỉ xét ô trống và chưa được kiểm tra
            if (m_board[y][x] == StoneType::Empty && !visited[y][x]) {

                // Bắt đầu thuật toán lan truyền (BFS) để tìm vùng trống này
                std::vector<std::pair<int, int>> region;
                std::queue<std::pair<int, int>> q;

                q.push({x, y});
                visited[y][x] = true;

                bool touchBlack = false;
                bool touchWhite = false;

                while(!q.empty()){
                    std::pair<int, int> curr = q.front();
                    q.pop();
                    region.push_back(curr);

                    // Kiểm tra 4 hướng xung quanh (DX, DY đã có sẵn ở đầu file GameLogic.cpp)
                    for (int i=0; i<4; ++i) {
                        int nx = curr.first + DX[i];
                        int ny = curr.second + DY[i];

                        // Bỏ qua nếu ra ngoài bàn cờ
                        if (nx < 0 || nx >= m_boardSize || ny < 0 || ny >= m_boardSize) continue;

                        // Kiểm tra xem vùng này có chạm vào quân cờ nào không
                        if (m_board[ny][nx] == StoneType::Black) {
                            touchBlack = true;
                        }
                        else if (m_board[ny][nx] == StoneType::White) {
                            touchWhite = true;
                        }
                        else if (m_board[ny][nx] == StoneType::Empty && !visited[ny][nx]) {
                            // Nếu là ô trống chưa thăm, thêm vào hàng đợi để loang tiếp
                            visited[ny][nx] = true;
                            q.push({nx, ny});
                        }
                    }
                }

                // 3. Xác định chủ sở hữu vùng đất này
                TerritoryOwner owner = TerritoryOwner::Neutral; // Vùng trung lập (Dame)

                if (touchBlack && !touchWhite) {
                    owner = TerritoryOwner::Black; // Chỉ chạm Đen -> Đất của Đen
                }
                else if (!touchBlack && touchWhite) {
                    owner = TerritoryOwner::White; // Chỉ chạm Trắng -> Đất của Trắng
                }
                // Nếu chạm cả 2 hoặc không chạm ai -> Vùng trung lập (Neutral)

                // 4. Gán chủ sở hữu cho toàn bộ các ô trong vùng vừa tìm được
                for (auto& p : region) {
                    territory[p.second][p.first] = owner;
                }
            }
        }
    }
    return territory;
}
