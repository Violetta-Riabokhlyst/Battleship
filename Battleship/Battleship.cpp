#include <iostream>
#include <fstream>
#include <exception>

class Player
{
protected:
    char myMatrix[5][5];
    char enemyMatrix[5][5];
    int score;

public:
    Player()
    {
        score = 0;
        fillMatrix(myMatrix);
        fillMatrix(enemyMatrix);
    }

    void fillMatrix(char matrix[5][5])
    {
        for (int i = 0; i < 5; ++i)
            for (int j = 0; j < 5; ++j)
                matrix[i][j] = '~';
    }

    void randomFill()
    {
        int count = 0;
        while (count < 4)
        {
            int x = rand() % 5;
            int y = rand() % 5;

            if (myMatrix[x][y] == '~')
            {
                myMatrix[x][y] = '|';
                count++;
            }
        }
    }

    void printMatrix(char matrix[5][5])
    {
        for (int i = 0; i < 5; ++i)
        {
            for (int j = 0; j < 5; ++j)
                std::cout << matrix[i][j] << " ";
            std::cout << std::endl;
        }
    }

    bool shoot(Player& enemy, int row, int col)
    {
        if (row < 0 || row >= 5 || col < 0 || col >= 5)
            throw std::runtime_error("Wrong coordinates!\n");

        char symbol = enemy.myMatrix[row][col];

        if (symbol == '|')
        {
            enemy.myMatrix[row][col] = 'X';
            enemyMatrix[row][col] = 'X';
            score++;
            return true;
        }
        if (symbol == '~')
        {
            enemy.myMatrix[row][col] = '.';
            enemyMatrix[row][col] = '.';
            return false;
        }
        return false;
    }

    int getScore() const
    {
        return score;
    }

    void printMyTable()
    {
        printMatrix(myMatrix);
    }

    void printEnemyTable()
    {
        printMatrix(enemyMatrix);
    }
};

class Computer : public Player
{
public:
    void randomShoot(Player& enemy)
    {
        int row, col;
        while (true)
        {
            row = rand() % 5;
            col = rand() % 5;
            if (enemyMatrix[row][col] == '~')
                break;
        }

        std::cout << "Computer shoots at row " << row + 1 << " col " << col + 1 << std::endl;

        shoot(enemy, row, col);
    }
};

void saveResult(const char* winner, int playerScore, int computerScore)
{
    std::ofstream file("last_round.txt");
    file << winner << std::endl;
    file << playerScore << std::endl;
    file << computerScore << std::endl;
    file.close();
}

void printLastResult()
{
    std::ifstream file("last_round.txt");
    if (!file)
        return;

    char winner[20];
    int pScore, cScore;

    file >> winner >> pScore >> cScore;

    std::cout << "\nLAST ROUND RESULT:\n";
    std::cout << "Winner: " << winner << std::endl;
    std::cout << "Player score: " << pScore << std::endl;
    std::cout << "Computer score: " << cScore << std::endl;
}



int main()
{
    srand(time(0));

    Player player;
    Computer computer;

    player.randomFill();
    computer.randomFill();

    while (true)
    {
        try
        {
            int row, col;
            std::cout << "Enter row (1-5): ";
            std::cin >> row;
            std::cout << "Enter col (1-5): ";
            std::cin >> col;

            bool hit = player.shoot(computer, row - 1, col - 1);

            if (hit)
                std::cout << "YOU SCORED!\n";
            else
                std::cout << "You missed\n";

            std::cout << "Your enemy table:\n";
            player.printEnemyTable();

            if (player.getScore() == 4)
            {
                std::cout << "YOU WON!\n";
                saveResult("Player", player.getScore(), computer.getScore());
                printLastResult();
                break;
            }

            computer.randomShoot(player);
            std::cout << "Your table:\n";
            player.printMyTable();

            if (computer.getScore() == 4)
            {
                std::cout << "COMPUTER WON!\n";
                saveResult("Computer", player.getScore(), computer.getScore());
                printLastResult();
                break;
            }
        }
        catch (std::exception &ex)
        {
            std::cout << ex.what();
        }
    }

    return 0;
}
