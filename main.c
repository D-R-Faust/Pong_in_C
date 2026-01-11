/*******************************************************************************************
*   Welcome to my C implementation of Pong!
*
*   To run this game, you have to compile it.
*   1) install raylib on your machine.
*   2) in terminal type:    gcc main.c -lraylib -lm
*   3) in terminal type:    ./a.out
*
*   If you want to expand or improve on this, you can trouble shoot like if you have
*   gcc install:
*       # Build with debug symbols
*       gcc -g -O0 -Wall -Wextra -o pong pong.c
*       # Start gdb
*       gdb ./pong
*       # Common gdb commands
*       break main               # breakpoint at start of main()
*       break pong.c:45          # breakpoint at line 45
*       run                      # start program
*       next                     # step over
*       step                     # step into
*       continue                 # resume
*       print variable_name      # inspect a variable
*       watch variable_name      # break when it changes
*       info locals              # list locals
*       quit                     # exit gdb
*
*   Example originally created with raylib Version 5.5 (As of 1/11/2026)
********************************************************************************************/
// EXTERNAL LIBRARIES
#include <math.h>
#include "raylib.h"
#include <stdbool.h>


//  MACROS
#define PADDLE_SPEED 7.0f
#define BALL_INIT_SPEED 5.0f
#define BALL_SPEED_MULT 1.3f
#define SPEED_ADD 5.0f
#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720
#define PWIDTH 10
#define PHEIGHT 80
#define BALL 10
#define EDGE 40
#define FPS 60
#define WIN 3


// STRUCTS
typedef struct {
    Rectangle rec; //=  (Rectangle){ x, y, width, height }
} GameObject;


// ENUMS
typedef enum {
    START,  // Beginning of the game, before the first serve
    SERVE,  // Waiting on 'ENTER' press to serve ball
    PLAY,   // Ball is in play, bouncing around
    DONE    // Game is over, with a victor, ready to restart
} GameState;

//  GLOBAL VARIABLES
int randValue;
int left_score;
int right_score;
Font fontTtf;
GameObject l_paddle;
GameObject r_paddle;
GameObject ball;
GameState game_state;
int ball_x_speed;
int ball_y_speed;
int serving_player;
Sound paddle_hit;
Sound score;
Sound wall_hit;

//  PROTOTYPES
void Init();
void DeInitialize();
void Update();
void Draw();
void Input();
void BoundryChecking();
void ServeBall();
void ResetBall();
void ReverseBallDirection();
void LoadAssets();


//------------------------------------------------------------------------------------
//  Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "PONG in RAYLIB 5.5");
    InitAudioDevice();      // Initialize audio device
    SetWindowMaxSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    SetWindowMinSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    SetTargetFPS(FPS);               // Set our game to run at 60 frames-per-second
    // SetRandomSeed(0xaabbccff); // Custom seed if desired (for trouble shooting)
    randValue = GetTime();  // Get operating system time. Cross-platform
    LoadAssets();
    game_state = START;
    Init();
    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Get user input
        Input();

        // Boundry checking
        BoundryChecking();

        // Update any variables
        Update();

        // Draw
        Draw();
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    DeInitialize();
    //--------------------------------------------------------------------------------------
    return 0;
}


// Load any dependencies or assets
void LoadAssets()
{
    fontTtf = LoadFontEx("font.ttf", 32, 0, 250);
    paddle_hit = LoadSound("sounds/paddle_hit.wav");
    score = LoadSound("sounds/score.wav");
    wall_hit = LoadSound("sounds/wall_hit.wav");
}


// Initializes game variables
void Init()
{
    left_score = 0;
    right_score = 0;
    l_paddle.rec = (Rectangle){ EDGE, (SCREEN_HEIGHT/2) - EDGE, PWIDTH, PHEIGHT };
    r_paddle.rec = (Rectangle){ SCREEN_WIDTH - EDGE, (SCREEN_HEIGHT/2) - EDGE, PWIDTH, PHEIGHT };
    ResetBall();
    // Choose randomly player 0 (Right serves) or player 1 (Left serves)
    int result = GetRandomValue(0, 1);
    serving_player = (result - floor(result) > 0.5) ? ceil(result) : floor(result);
}


// Updates all drawing capabilities to screen
void Draw()
{
    BeginDrawing();
    //  Put all drawing code between BeginDrawing() and EndDrawing()
    //--------------------------------------------------------------------------------------
    ClearBackground(BLACK);
    if (game_state == START)
    {
        DrawText("A and D keys for left paddle", SCREEN_WIDTH/2-175, SCREEN_HEIGHT/2-96, 24, WHITE);
        DrawText("Press ESC to Exit", SCREEN_WIDTH/2-100, SCREEN_HEIGHT/2-64, 24, GREEN);
        DrawText("Press ENTER to serve", SCREEN_WIDTH/2-135, SCREEN_HEIGHT/2-32, 24, GREEN);
    }
    if (game_state == PLAY || game_state == SERVE)
    {
        DrawText(TextFormat("L SCORE:\t%i", left_score), 75, 25, 24, WHITE);
        DrawText(TextFormat("R SCORE:\t%i", right_score), SCREEN_WIDTH - 200, 25, 24, WHITE);
        DrawRectangleRec(l_paddle.rec, WHITE);
        DrawRectangleRec(r_paddle.rec, WHITE);
        DrawRectangleRec(ball.rec, WHITE);
    }
    if (game_state == DONE)
    {
        DrawText("Press ESC to Exit", SCREEN_WIDTH/2-130, SCREEN_HEIGHT/2-96, 24, GREEN);

        if (left_score > right_score)
        {
            DrawText("Left player won!", SCREEN_WIDTH/2-120, SCREEN_HEIGHT/2-64, 24, WHITE);
        }
        else
        {
            DrawText("Right player won!", SCREEN_WIDTH/2-120, SCREEN_HEIGHT/2-64, 24, WHITE);
        }
        DrawText("GAME OVER!", SCREEN_WIDTH/2-90, SCREEN_HEIGHT/2-32, 24, WHITE);
    }
    //--------------------------------------------------------------------------------------
    EndDrawing();
}


//  Process player input
void Input()
{
    if (game_state == PLAY)
    {
        // Left paddle input
        if (IsKeyDown(KEY_W)) l_paddle.rec.y -= PADDLE_SPEED;
        if (IsKeyDown(KEY_S)) l_paddle.rec.y += PADDLE_SPEED;

        // Right paddle input
        //if (IsKeyDown(KEY_UP)) r_paddle.rec.y -= PADDLE_SPEED;
        //if (IsKeyDown(KEY_DOWN)) r_paddle.rec.y += PADDLE_SPEED;
        r_paddle.rec.y = ball.rec.y;
        return;
    }

    // Serve the ball
    if (IsKeyDown(KEY_ENTER) && (game_state == SERVE || game_state == START))
    {
        ServeBall();    // Helper method
        game_state = PLAY;
        return;
    }
}


// Update games variables here
void Update()
{
    ball.rec.x += ball_x_speed;
    ball.rec.y += ball_y_speed;
}


// AABB Collision Detection
void BoundryChecking()
{
    // Making sure paddles don't go off screen
    //--------------------------------------------------------------------------------------
    if (l_paddle.rec.y <= 0) l_paddle.rec.y = 0;
    if (l_paddle.rec.y >= SCREEN_HEIGHT - PHEIGHT) l_paddle.rec.y = SCREEN_HEIGHT - PHEIGHT;
    if (r_paddle.rec.y <= 0) r_paddle.rec.y = 0;
    if (r_paddle.rec.y >= SCREEN_HEIGHT - PHEIGHT) r_paddle.rec.y = SCREEN_HEIGHT - PHEIGHT;
    //--------------------------------------------------------------------------------------

    // Making sure ball doesn't go out of bounds on Y axis
    //--------------------------------------------------------------------------------------
    if (ball.rec.y <= 0)
    {
        ball.rec.y = 0;
        ball_y_speed = -ball_y_speed;
        PlaySound(wall_hit);
    }
    if (ball.rec.y >= SCREEN_HEIGHT - BALL)
    {
        ball.rec.y = SCREEN_HEIGHT - BALL;
        ball_y_speed = -ball_y_speed;
        PlaySound(wall_hit);
    }
    //--------------------------------------------------------------------------------------

    // Making sure when balls hits X bounds, update score, reset ball
    //--------------------------------------------------------------------------------------
    if (ball.rec.x <= 0)                    //Right served ball
    {
        PlaySound(score);
        ResetBall();
        ++right_score;
        if (right_score == WIN) game_state = DONE;
        else game_state = SERVE;
        serving_player = 1;
    }
    if (ball.rec.x >= SCREEN_WIDTH - BALL)  // Left served ball
    {
        PlaySound(score);
        ResetBall();
        ++left_score;
        if (left_score == WIN) game_state = DONE;
        else game_state = SERVE;
        serving_player = 0;
    }
    //--------------------------------------------------------------------------------------

    // Checking collision with paddles and updating velocity
    //--------------------------------------------------------------------------------------
    // Left paddle collision
    if (ball.rec.x < l_paddle.rec.x + PWIDTH        // ball extends past paddle's left edge
        && ball.rec.x > l_paddle.rec.x              // ball is left of paddles right edge
        && ball.rec.y > l_paddle.rec.y              // ball extends below paddle's top edge
        && ball.rec.y < l_paddle.rec.y + PHEIGHT)   // ball is above paddle's bottom edge
    {
        // Moves ball SLIGHTLY in front of left paddle (avoids being stuck IN paddle)
        ball.rec = (Rectangle){
            l_paddle.rec.x + PWIDTH + 1,   /* x  – new left edge */
            ball.rec.y,                    /* y  – keep current vertical position */
            BALL,                          /* width  */
            BALL                           /* height */
        };
        ReverseBallDirection();
        PlaySound(paddle_hit);
    }
    // Right paddle collision
    if (ball.rec.x + BALL > r_paddle.rec.x          // ball passes paddle's left edge
        && ball.rec.x < r_paddle.rec.x + PWIDTH     // ball is right of paddles right edge
        && ball.rec.y + BALL > r_paddle.rec.y       // ball extends below paddle's top edge
        && ball.rec.y < r_paddle.rec.y + PHEIGHT)   // ball is above paddle's bottom edge
    {
        // Moves ball SLIGHTLY in front of right paddle (avoids being stuck IN paddle)
        ball.rec = (Rectangle){
            r_paddle.rec.x - PWIDTH - 1,   /* x  – new left edge */
            ball.rec.y,                    /* y  – keep current vertical position */
            BALL,                          /* width  */
            BALL                           /* height */
        };
        ReverseBallDirection();
        PlaySound(paddle_hit);
    }
    //--------------------------------------------------------------------------------------
}


// Serving ball helper method
void ServeBall()
{
    float tmpx = 0.0f;
    float tmpy = 0.0f;
    float len;

    /* Keep generating until we have a non‑zero vector AND neither component is 0 */
    do {
        tmpy = (float)GetRandomValue(-150, 150);

        if (serving_player == 1)
            tmpx = (float)GetRandomValue(10, 100);
        else
            tmpx = -(float)GetRandomValue(10, 100);

        len = sqrtf(tmpx*tmpx + tmpy*tmpy);
    }/* Reject if the vector is zero OR the X component is too small (near‑vertical) */
    while (len == 0.0f
        || fabsf(tmpx) < 15
        || fabsf(tmpy) < 15);

    /* Guard against a zero vector */
    if (len == 0.0f) {
        /* Pick a default direction, e.g. to the upper-right */
        tmpx = 1.0f; tmpy = 1.0f; len = 1.0f;
    }

    /* Normalized direction */
    float dirX = tmpx / len;
    float dirY = tmpy / len;

    ball_x_speed = dirX * BALL_INIT_SPEED;
    ball_y_speed = dirY * BALL_INIT_SPEED;
}


// Resets ball's location and velocity
void ResetBall()
{
    ball.rec = (Rectangle){ (SCREEN_WIDTH/2) - (BALL/2), (SCREEN_HEIGHT/2) - (BALL/2), BALL, BALL };
    ball_x_speed = 0;
    ball_y_speed = 0;
}


// Reverse the ball's direction after a paddle hit
void ReverseBallDirection()
{
    ball_x_speed = -ball_x_speed * BALL_SPEED_MULT; // Reverse X dir, give speed
    if (ball_y_speed != 0.0f)                     /* avoid division by zero */
    {
        /* Remember whether we were moving up or down */
        int sign = (ball_y_speed > 0.0f) ? 1 : -1;

        ball_y_speed *= BALL_SPEED_MULT;

        /* Clamp to a reasonable maximum so the ball never goes berserk */
        const float MAX_Y_SPEED = 200.0f;        /* pixels per frame – adjust to taste */
        if (ball_y_speed > MAX_Y_SPEED) ball_y_speed = MAX_Y_SPEED;

        /* Re‑apply the original sign */
        ball_y_speed = sign * ball_y_speed;
    }
    else
    {
        /* Edge case: the ball was moving perfectly horizontally.
           Give it a small vertical kick so it won’t get stuck forever. */
        ball_y_speed = (float)GetRandomValue(-20, 20);
    }
}


// DeInitializes any external resources used to prevent leaks
void DeInitialize()
{
    UnloadFont(fontTtf);
    UnloadSound(paddle_hit);
    UnloadSound(score);
    UnloadSound(wall_hit);
    CloseAudioDevice();
    CloseWindow();        // Close window and OpenGL context
}
