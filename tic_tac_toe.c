#include <windows.h>
#include <tchar.h>

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

char board[9] = { '1','2','3','4','5','6','7','8','9' };
int currentPlayer = 1;

HWND buttons[9];

int checkWinner() {
    int winCombo[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };
    for (int i=0; i<8; i++) {
        if (board[winCombo[i][0]] == board[winCombo[i][1]] &&
            board[winCombo[i][1]] == board[winCombo[i][2]]) {
            return 1;
        }
    }
    return 0;
}

void resetGame(HWND hwnd) {
    for (int i=0; i<9; i++) {
        board[i] = '1' + i;
        SetWindowText(buttons[i], _T(" "));
        EnableWindow(buttons[i], TRUE);
    }
    currentPlayer = 1;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
    LPSTR lpCmdLine, int nCmdShow)
{
    WNDCLASS wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = _T("TicTacToeClass");
    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0, wc.lpszClassName, _T("Tic Tac Toe"),
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 300, 350,
        NULL, NULL, hInstance, NULL);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        int x = 20, y = 20, w = 70, h = 70, id = 100;
        for (int i=0; i<9; i++) {
            buttons[i] = CreateWindow(
                _T("BUTTON"), _T(" "),
                WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                x, y, w, h, hwnd, (HMENU)(id+i),
                ((LPCREATESTRUCT)lParam)->hInstance, NULL);
            x += 80;
            if ((i+1)%3 == 0) { x = 20; y += 80; }
        }
    } break;

    case WM_COMMAND: {
        int id = LOWORD(wParam) - 100;
        if (id >=0 && id < 9 && board[id] == '1'+id) {
            board[id] = (currentPlayer == 1) ? 'X' : 'O';
            SetWindowText(buttons[id], (currentPlayer==1)?_T("X"):_T("O"));
            EnableWindow(buttons[id], FALSE);

            if (checkWinner()) {
                MessageBox(hwnd, (currentPlayer==1)?_T("Player 1 Wins!"):_T("Player 2 Wins!"), _T("Game Over"), MB_OK);
                resetGame(hwnd);
            } else {
                currentPlayer = (currentPlayer==1) ? 2 : 1;
            }
        }
    } break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

