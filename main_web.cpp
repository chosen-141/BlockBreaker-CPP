#include "raylib.h"

int main()
{
  InitWindow(800, 600, "Block Breaker");
  InitAudioDevice();
  Sound brickHit = LoadSound("hit.wav");
  Sound gameover = LoadSound("gameover.wav");
  Sound bounce = LoadSound("bounce.wav");
  Sound error = LoadSound("error.wav");
  Sound start = LoadSound("start.wav");
  SetTargetFPS(60);

  int rectangleX = 300;
  int rectangleHorizontal = 6;
  int ballX = 400;
  int ballY = 480;
  int ballSpeedX = 4;
  int ballSpeedY = -4;
  int score = 0;
  int lives = 3;
  int bricksRemaining = 24;
  float waveOffsetY = 0.0f;

  bool brickAlive[3][8];
  int brickPoints[3][8];
  bool bonusBrick[3][8] = {};

  int bonusesPlaced = 0;

  while (bonusesPlaced < 4)
  {
    int row = GetRandomValue(0, 2);
    int col = GetRandomValue(0, 7);

    if (!bonusBrick[row][col])
    {
      bonusBrick[row][col] = true;
      bonusesPlaced++;
    }
  }

  for (int row = 0; row < 3; row++)
  {
    for (int col = 0; col < 8; col++)
    {
      brickAlive[row][col] = true;

      brickPoints[row][col] = (3 - row) * 10;

      if (bonusBrick[row][col])
      {
        brickPoints[row][col] *= 2;
      }
    }
  }

  while (!WindowShouldClose())
  {

    if (lives == 0 && IsKeyPressed(KEY_R))
    {
      PlaySound(start);
      lives = 3;
      score = 0;
      rectangleX = 300;
      ballX = 400;
      ballY = 480;
      ballSpeedX = 4;
      ballSpeedY = -4;
      bricksRemaining = 24;
      waveOffsetY = 0.0f;

      for (int row = 0; row < 3; row++)
      {
        for (int col = 0; col < 8; col++)
        {
          brickAlive[row][col] = true;
        }
      }
    }

    if (waveOffsetY < 0.0f)
    {
      waveOffsetY += 3.0f;

      if (waveOffsetY > 0.0f)
      {
        waveOffsetY = 0.0f;
      }
    }

    // Paddle movement
    if (IsKeyDown(KEY_A))
    {
      rectangleX -= rectangleHorizontal;
    }

    if (IsKeyDown(KEY_D))
    {
      rectangleX += rectangleHorizontal;
    }

    if (rectangleX < 0)
    {
      rectangleX = 0;
    }

    if (rectangleX > 600)
    {
      rectangleX = 600;
    }

    ballX += ballSpeedX;
    ballY += ballSpeedY;

    if (ballX > 790)
    {
      ballX = 790;
      ballSpeedX = -ballSpeedX;
    }
    if (ballX < 10)
    {
      ballX = 10;
      ballSpeedX = -ballSpeedX;
    }
    if (ballY < 10)
    {
      ballY = 10;
      ballSpeedY = -ballSpeedY;
    }
    if (ballSpeedY > 0 &&
        ballX + 10 >= rectangleX &&
        ballX - 10 <= rectangleX + 200 &&
        ballY + 10 >= 500 &&
        ballY - 10 <= 515)
    {
      ballY = 490;
      ballSpeedY = -ballSpeedY;
      PlaySound(bounce);
    }

    if (ballY - 10 > 600 && lives > 0)
    {
      lives--;

      ballX = 400;
      ballY = 480;
      PlaySound(error);

      if (lives > 0)
      {
        ballSpeedX = 4;
        ballSpeedY = -4;
      }
      else
      {
        ballSpeedX = 0;
        ballSpeedY = 0;

        PlaySound(gameover);
      }
    }

    bool hitBrick = false;

    for (int row = 0; row < 3 && !hitBrick; row++)
    {
      for (int col = 0; col < 8; col++)
      {
        Rectangle brick = {
            (float)(45 + col * 90),
            (float)(60 + row * 35) + waveOffsetY,
            80,
            25};

        if (brickAlive[row][col] &&
            CheckCollisionCircleRec(
                {(float)ballX, (float)ballY},
                10,
                brick))
        {
          brickAlive[row][col] = false;
          PlaySound(brickHit);

          // increase score
          score += brickPoints[row][col];

          // Decrease leftover bricks
          bricksRemaining--;

          // Bounce the ball
          ballSpeedY = -ballSpeedY;

          hitBrick = true;
          if (bricksRemaining == 0)
          {
            for (int r = 0; r < 3; r++)
            {
              for (int c = 0; c < 8; c++)
              {
                brickAlive[r][c] = true;
              }
            }

            bricksRemaining = 24;
            waveOffsetY = -180.0f;
          }

          break;
        }
      }
    }
    BeginDrawing();

    ClearBackground(BLACK);
    for (int i = 0; i < lives; i++)
    {
      float heartX = 35 + i * 36;

      DrawCircle(heartX - 6, 23, 8, RED);
      DrawCircle(heartX + 6, 23, 8, RED);

      DrawTriangle(
          {heartX, 40},
          {heartX + 14, 23},
          {heartX - 14, 23},
          RED);
    }

    // Display score in the center
    const char *scoreText = TextFormat("Score: %d", score);
    int scoreWidth = MeasureText(scoreText, 24);

    DrawText(scoreText, (800 - scoreWidth) / 2, 15, 24, WHITE);

    // Draw paddle
    DrawRectangle(rectangleX, 500, 200, 15, BLUE);

    // Draw ball
    DrawCircle(ballX, ballY, 10, WHITE);

    // DRAW BRICKS
    for (int row = 0; row < 3; row++)
    {
      for (int col = 0; col < 8; col++)
      {
        if (brickAlive[row][col])
        {
          Rectangle brick = {
              (float)(45 + col * 90),
              (float)(60 + row * 35) + waveOffsetY,
              80,
              25};

          Color brickColor;

          if (row == 0)
          {
            brickColor = RED;
          }
          else if (row == 1)
          {
            brickColor = ORANGE;
          }
          else
          {
            brickColor = GREEN;
          }
          bool isBonus = bonusBrick[row][col];

          if (isBonus)
          {
            brickColor = YELLOW;
          }

          DrawRectangleRounded(brick, 0.3f, 8, brickColor);

          Color textColor = WHITE;

          if (row == 1 || row == 2 || isBonus)
          {
            textColor = BLACK;
          }

          if (isBonus)
          {
            const char *bonusText =
                TextFormat("%d BONUS", brickPoints[row][col]);

            int textWidth = MeasureText(bonusText, 12);

            DrawText(
                bonusText,
                (int)brick.x + (80 - textWidth) / 2,
                (int)brick.y + 7,
                12,
                BLACK);
          }
          else
          {
            const char *pointsText =
                TextFormat("%d", brickPoints[row][col]);

            int textWidth = MeasureText(pointsText, 18);

            DrawText(
                pointsText,
                (int)brick.x + (80 - textWidth) / 2,
                (int)brick.y + 3,
                18,
                textColor);
          }
        }
      }
    }
    // Game over screen
    if (lives == 0)
    {
      const char *gameOverText = "GAME OVER";

      int textWidth = MeasureText(gameOverText, 48);

      DrawText(
          gameOverText,
          (800 - textWidth) / 2,
          280,
          48,
          RED);
    }

    EndDrawing();
  }

  CloseAudioDevice();
  CloseWindow();

  return 0;
}