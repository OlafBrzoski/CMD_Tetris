#include <iostream>
#include <thread>
#include <conio.h>
#include <windows.h>

void ShowConsoleCursor();
void Input(bool &R,bool &L, bool &Space, bool &loop);
void print(char matrix [20][10],int &score);

void movement(char matrix[20][10],bool &Space, bool &d ,bool &a) {
    static int position_y = 0;
    static int position_x = 4;
    matrix[position_y][0] = '#';
    if (position_y != 0) {
        matrix[position_y-1][0] = '*';
    }
    if (position_y == 20) {
        Space = false;
        position_y = 0;
    }
    if (position_y < 20) {
        position_y++;
    }
}

int main() {
    ShowConsoleCursor();
    bool m_loop = true;
    char matrix[20][10] = {
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
        {'*','*','*','*','*','*','*','*','*','*'},
    };
    int score = 0;
    bool space = false;
    while (m_loop) {
        int time = 400;
        //variables for INPUT
        bool a = false;
        bool d = false;

        if (space) {
            time = 100;
        }

        //Functions
        movement(matrix, space);
        print(matrix,score);
        Input(d,a,space,m_loop);

        std::this_thread::sleep_for(std::chrono::milliseconds(time));
    }
    return 0;
}

void Input(bool &R,bool &L, bool &Space, bool &loop) {
    if (_kbhit()) {
        char leather = _getch();
        if (leather == 'q' || leather == 'Q') {
            loop = false;
        }
        if (leather == 's' || leather == 'S') {
            Space = true;
        }
    }
}

// printing the game to the screen
void print(char matrix [20][10],int &score) {
    std::system("cls");
    for (int i = 0; i < 20; i++) {
        std::cout.width(10);
        for (int j = 0; j < 10; j++) {
            std::cout << matrix[i][j] << " ";
        }
        if (i == 0) {
            std::cout.width(10);
            std::cout << "Score: " <<score;
        }
        std::cout << std::endl;
    }
}

//This function is responsible for hiding the cursor in the terminal
void ShowConsoleCursor() {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);

    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(out, &cursorInfo);
}