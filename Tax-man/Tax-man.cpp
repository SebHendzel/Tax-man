// Tax-man.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFPhysics.h>
using namespace std;

int main()
{
    RenderWindow window(VideoMode(930, 930), "Tac-man");
    window.setFramerateLimit(60);
    int score(0);

    CircleShape ball(12.5f); //Making the ball

    ball.setFillColor(Color::Yellow);
    ball.setOrigin(Vector2f(12.5f, 12.5f)); //Center is's visual look with its physics look
    ball.setPosition(Vector2f(930/2, 550.f));
    
    Vector2f direction(0.f, -1.f); //default direction
    float speed = 250.f;

    CircleShape ghost(12.5f); //smae stuff but for the ghost
    ghost.setFillColor(Color::Red);
    ghost.setOrigin(Vector2f(12.5f, 12.5f));
    ghost.setPosition(Vector2f(45.f, 100.f));
    Vector2f Ghostdirection(0.f, -1.f);
    float Ghostspeed = 200.f;

    CircleShape collector(12.5f); //smae stuff but for the ghost
    collector.setFillColor(Color::Green);
    collector.setOrigin(Vector2f(12.5f, 12.5f));
    collector.setPosition(Vector2f(45.f, 100.f));
    Vector2f Collectordirection(0.f, -1.f);
    float Collectorspeed = 400.f;
    int map[31][31] = //I did a 31x31 array with numbers to each spot on the grid to make a map
    {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,1,1,0,1,1,1,0,1,1,0,1,1,1,0,1,0,1,1,0,1,1,1,1,0,1,0,1},
    {1,0,1,0,0,0,0,0,0,1,0,0,0,0,2,2,2,0,1,0,0,0,0,0,0,0,0,0,1,0,1},
    {1,0,1,0,1,1,1,1,0,1,1,1,0,0,1,1,1,0,1,1,0,0,1,1,1,1,1,0,1,0,1},
    {1,0,0,0,0,0,0,1,0,0,0,1,0,0,0,1,0,0,1,0,0,1,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,1,1,0,1,1,1,0,1,0,1,0,1,0,1,1,0,1,1,0,1,1,1,1,0,1,0,1},
    {1,0,1,0,0,0,0,0,0,1,0,0,0,1,0,1,0,1,1,0,0,0,0,1,1,0,0,0,1,0,1},
    {1,0,1,0,1,1,1,0,0,1,1,1,0,1,0,1,0,1,1,0,1,0,1,1,1,0,1,1,1,0,1},
    {1,0,0,0,0,0,1,0,0,0,0,1,0,0,0,2,0,0,0,0,1,0,0,0,0,0,1,0,0,0,1},
    {1,0,1,0,1,0,1,1,1,0,0,1,0,1,1,0,1,1,1,2,1,2,1,1,1,0,0,0,1,0,1},
    {1,0,0,0,1,0,0,0,0,0,0,1,0,1,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,1},
    {1,0,1,0,0,0,1,0,1,1,0,1,0,1,0,1,0,0,0,0,1,1,0,1,1,0,1,1,1,0,1},
    {1,0,1,1,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,0,1,0,0,1},
    {1,0,0,0,0,0,1,1,0,1,1,1,0,1,0,1,0,1,0,1,1,0,1,1,0,1,0,0,0,0,1},
    {1,1,1,2,1,0,0,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,1,1,2,1,0,1},
    {1,1,1,2,1,1,1,1,2,1,1,0,1,1,1,2,1,1,1,0,1,1,1,1,0,1,1,2,1,0,1},
    {1,1,1,2,1,1,0,0,0,1,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,1,1,2,1,0,1},
    {1,0,0,0,0,0,0,1,0,1,0,1,1,0,0,0,0,0,1,2,1,1,1,1,1,1,1,0,1,2,1},
    {1,0,1,1,0,1,0,0,0,2,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,1,0,0,0,0,1},
    {1,0,0,0,0,1,1,1,0,1,1,1,1,0,0,0,0,0,1,0,1,1,0,0,0,1,0,1,1,0,1},
    {1,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,1},
    {1,0,0,0,1,0,1,0,1,1,0,1,1,1,1,2,1,1,1,1,0,1,1,1,1,0,1,0,0,0,1},
    {1,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,0,1,0,0,0,0,0,0,1,1,1,0,1},
    {1,0,1,1,1,1,0,1,1,1,0,1,1,0,0,0,0,0,0,1,0,1,1,1,0,1,1,1,1,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,1,0,1,1,1,1,0,1,1,1,0,0,1,1,1,0,1,1,0,1,1,1,1,0,1,1,1,0,1},
    {1,0,1,0,0,0,0,1,0,0,0,1,0,0,2,2,2,0,1,0,0,1,0,0,0,0,0,1,0,0,1},
    {1,0,0,0,1,1,0,1,1,1,0,1,1,0,1,1,1,0,1,0,1,1,0,1,1,1,0,1,0,1,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };
    int pellets[31][31] = { 0 };
    int tolls[31][31] = { 0 };
    for (int y = 0; y < 31; y++)
    {
        for (int x = 0; x < 31; x++)
        {
            if (map[y][x] == 0)
            {
                pellets[y][x] = 1; //If the spot on the map from 0 to 31 is zero, then set pellet to one, adding it to the open spaces
            }
            if (map[y][x] == 2)
            {
                tolls[y][x] = 50;
            }
        }
    }

    

    CircleShape pellet(5.f);
    pellet.setFillColor(Color::White);
    pellet.setOrigin(Vector2f(5.f, 5.f)); //pellets

    float wallSize = 30.f;
    RectangleShape wall(Vector2f(wallSize, wallSize)); //Adding the walls on the grid
    wall.setFillColor(Color::Blue);

    RectangleShape toll(Vector2f(wallSize, wallSize)); //tolls
    toll.setFillColor(Color::Green);

    Text scoreText; 
    Font font;
    if (!font.loadFromFile("arial.ttf")) {
        cout << "Couldn't load font arial.ttf" << endl;
        exit(1); //getting the font for later
    }
    scoreText.setFont(font);

    int previousPlayerX = -1; 
    int previousPlayerY = -1;
    bool passingtoll = false;
    
    Clock clock;
    Time lastTime(clock.getElapsedTime());
    Time currentTime(lastTime);

    Clock Collector;

    long life = 0;

    while (life < 3) { //loops until you have 0 lives
        currentTime = clock.getElapsedTime();
        Time deltaTime = currentTime - lastTime;
        lastTime = currentTime;
        
        int playerX = ball.getPosition().x / wallSize;
        int playerY = ball.getPosition().y / wallSize; //sets the player's position on an x,y coordinate

        int ghostX = ghost.getPosition().x / wallSize; //same for the ghost
        int ghostY = ghost.getPosition().y / wallSize;

        float centerX = playerX * wallSize + wallSize / 2; //centers the player with the walls
        float centerY = playerY * wallSize + wallSize / 2;
        float differenceX = abs(ball.getPosition().x - centerX);
        float differenceY = abs(ball.getPosition().y - centerY);

        float gcenterX = ghostX * wallSize + wallSize / 2; //same for the ghost
        float gcenterY = ghostY * wallSize + wallSize / 2;
        float gdifferenceX = abs(ghost.getPosition().x - gcenterX);
        float gdifferenceY = abs(ghost.getPosition().y - gcenterY);

        bool onTollTile = map[playerY][playerX] == 2;

        if (Keyboard::isKeyPressed(Keyboard::Up)) //using the centering, it allows the player to turn without getting stuck on the corners, this also prevents the player from turnign around. I do this for all of the directions.
        {
            if (differenceX < 5.f && map[playerY - 1][playerX] == 0 || (map[playerY - 1][playerX] == 2 && score >= 50))
            {
                if (direction != Vector2f(0.f, 1.f)) {


                    ball.setPosition(centerX, ball.getPosition().y);
                    direction = Vector2f(0.f, -1.f);
                }
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Down))
        {
            if (differenceX < 5.f && map[playerY + 1][playerX] == 0 || (map[playerY + 1][playerX] == 2 && score >= 50))
            {
                if (direction != Vector2f(0.f, -1.f)) {
                    ball.setPosition(centerX, ball.getPosition().y);
                    direction = Vector2f(0.f, 1.f);
                }
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Left))
        {
            if (differenceY < 5.f && map[playerY][playerX - 1] == 0 || (map[playerY][playerX - 1] == 2 && score >= 50))
            {
                if (direction != Vector2f(1.f, 0.f)) {


                    ball.setPosition(ball.getPosition().x, centerY);
                    direction = Vector2f(-1.f, 0.f);
                }
            }
        }

        if (Keyboard::isKeyPressed(Keyboard::Right))
        {
            if (differenceY < 5.f && map[playerY][playerX + 1] == 0 || (map[playerY][playerX + 1] == 2 && score >= 50))
            {
                if (direction != Vector2f(-1.f, 0.f)) {


                    ball.setPosition(ball.getPosition().x, centerY);
                    direction = Vector2f(1.f, 0.f);
                }
            }
        }

        Vector2f nextPosition = ball.getPosition() +
            (direction * speed * deltaTime.asSeconds());

        float radius = 12.5f; 

        int left = (nextPosition.x - radius) / wallSize;
        int right = (nextPosition.x + radius) / wallSize;
        int top = (nextPosition.y - radius) / wallSize;
        int bottom = (nextPosition.y + radius) / wallSize;


        if (left >= 0 && right < 31 && top >= 0 && bottom < 31) //the player keeps going when the grid has 0 or 2 as it's collision
        {
            if ((map[top][left] == 0 || (map[top][left] == 2 && (score >= 50 || passingtoll))) &&
                (map[top][right] == 0 || (map[top][right] == 2 && (score >= 50 || passingtoll))) &&
                (map[bottom][left] == 0 || (map[bottom][left] == 2 && (score >= 50 || passingtoll))) &&
                (map[bottom][right] == 0 || (map[bottom][right] == 2 && (score >= 50 || passingtoll))))
            {
                ball.setPosition(nextPosition);
            }
        }
        playerX = ball.getPosition().x / wallSize;
        playerY = ball.getPosition().y / wallSize;

        if (pellets[playerY][playerX] == 1)
        {
            pellets[playerY][playerX] = 0;
            score += 1;
        }

        if (tolls[playerY][playerX] > 0 && !passingtoll)
        {
            score -= 50;
            passingtoll = true;
            clock.restart();
        }

        if (passingtoll && clock.getElapsedTime().asSeconds() >= 2.f)
        {
            passingtoll = false;
        }

        if (playerX == ghostX && playerY == ghostY)
        {
            life += 1;

            ball.setPosition(Vector2f(930 / 2, 550.f));
            direction = Vector2f(0.f, -1.f);

            ghost.setPosition(Vector2f(45.f, 100.f));
            Ghostdirection = (Vector2f(0.f, -1.f));
        }
        if (gdifferenceX < 2.f && gdifferenceY < 2.f)
        {
            // Align ghost to the center
            ghost.setPosition(gcenterX, gcenterY);

            // Possible directions: up, down, left, right
            int dirX[4];
            int dirY[4];

            if (playerX > ghostX)
            {
                // Player is to the right
                int x[4] = { 1, 0, 0, -1 };
                int y[4] = { 0, 1, -1, 0 };

                for (int i = 0; i < 4; i++)
                {
                    dirX[i] = x[i];
                    dirY[i] = y[i];
                }
            }
            else if (playerX < ghostX)
            {
                // Player is to the left
                int x[4] = { -1, 0, 0, 1 };
                int y[4] = { 0, 1, -1, 0 };

                for (int i = 0; i < 4; i++)
                {
                    dirX[i] = x[i];
                    dirY[i] = y[i];
                }
            }
            else if (playerY > ghostY)
            {
                // Player is below
                int x[4] = { 0, -1, 1, 0 };
                int y[4] = { 1, 0, 0, -1 };

                for (int i = 0; i < 4; i++)
                {
                    dirX[i] = x[i];
                    dirY[i] = y[i];
                }
            }
            else
            {
                // Player is above
                int x[4] = { 0, -1, 1, 0 };
                int y[4] = { -1, 0, 0, 1 };

                for (int i = 0; i < 4; i++)
                {
                    dirX[i] = x[i];
                    dirY[i] = y[i];
                }
            }
            float bestDistance = 999999.f;

            for (int i = 0; i < 4; i++)
            {
                int nextX = ghostX + dirX[i];
                int nextY = ghostY + dirY[i];

                // Check if the next tile is open
                if (nextX >= 0 && nextX < 31 &&
                    nextY >= 0 && nextY < 31 &&
                    map[nextY][nextX] == 0 || nextX >= 0 && nextX < 31 &&
                    nextY >= 0 && nextY < 31 && map[nextY][nextX] == 2)
                {
                    // Prevent the ghost from immediately turning around
                    if (dirX[i] == -Ghostdirection.x &&
                        dirY[i] == -Ghostdirection.y)
                    {
                        continue;
                    }

                    // Calculate distance between this tile and the player
                    float distance =
                        abs(playerX - nextX) + abs(playerY - nextY);

                    // Choose the direction with the smallest distance
                    if (distance < bestDistance)
                    {
                        bestDistance = distance;[[]]

                        Ghostdirection = Vector2f(
                            dirX[i],
                            dirY[i]
                        );
                    }
                }
            }

        }


        Vector2f nextGhostPosition = ghost.getPosition() +
            (Ghostdirection * Ghostspeed * deltaTime.asSeconds());

         //sets the player's position on an x,y coordinate

        ghostX = ghost.getPosition().x / wallSize; //same for the ghost
        ghostY = ghost.getPosition().y / wallSize;

        int gleft = (nextGhostPosition.x - radius) / wallSize;
        int gright = (nextGhostPosition.x + radius) / wallSize;
        int gtop = (nextGhostPosition.y - radius) / wallSize;
        int gbottom = (nextGhostPosition.y + radius) / wallSize;

        if (gleft >= 0 && gright < 31 && gtop >= 0 && gbottom < 31)
        {
            if ((map[gtop][gleft] == 0 || map[gtop][gleft] == 2) &&
                (map[gtop][gright] == 0 || map[gtop][gright] == 2) &&
                (map[gbottom][gleft] == 0 || map[gbottom][gleft] == 2) &&
                (map[gbottom][gright] == 0 || map[gbottom][gright] == 2))
            {
                ghost.setPosition(nextGhostPosition);
            }
        }


        window.clear();

        for (int y = 0; y < 31; y++)
        {
            for (int x = 0; x < 31; x++)
            {
                if (map[y][x] == 1)
                {
                    wall.setPosition(Vector2f(x * wallSize, y * wallSize));

                    window.draw(wall); //draws walls on the grid
                }
            }
        }

        for (int y = 0; y < 31; y++)
        {
            for (int x = 0; x < 31; x++)
            {
                if (pellets[y][x])
                {
                    pellet.setPosition(Vector2f(x * wallSize + wallSize / 2, y * wallSize + wallSize / 2));

                    window.draw(pellet); //draws pellets along the grid
                }
            }
        }

        for (int y = 0; y < 31; y++)
        {
            for (int x = 0; x < 31; x++)
            {
                if (map[y][x] == 2)
                {
                    toll.setPosition(Vector2f(x * wallSize, y * wallSize));

                    window.draw(toll); //draws walls on the grid
                }
            }
        }
        scoreText.setString(to_string(score));
         FloatRect textBounds = scoreText.getGlobalBounds();
            scoreText.setPosition(
                Vector2f(930/2 - textBounds.width, 20 - textBounds.height));
            window.draw(scoreText);
        window.draw(ball);
        window.draw(ghost);
        window.display();
        
    }
}

