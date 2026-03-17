#pragma once

void tft_draw_maze();
void tft_draw_square_maze(int x, int y, byte v);

namespace maze
{
    const byte width = 8;
    const byte height = 9;
    byte maze[height][width];

    void generate2() {
        for (byte y = 0; y < height; y++) {
            for (byte x = 0; x < width; x++) {
                maze[y][x] = 1;
            }
        }

        byte x = 0, y = 0;

        while (y < height - 1) {
            Serial.print(x);
            Serial.print(", ");
            Serial.println(y);
            int dx = random(-8, 8);
            byte nx = constrain(int(x) + dx, 0, int(width - 1));
            for(byte _x = x; _x != nx; _x += (dx > 0) ? 1 : -1)
                maze[y][_x] = 0;
            maze[y][nx] = 0;
            x = nx;
            byte dy = random(-1, 3);
            byte ny = min(y + dy, height - 1);
            for(byte _y = y; _y != ny; _y += (dy > 0) ? 1 : -1)
                maze[_y][x] = 0;
            maze[ny][x] = 0;
            y = ny;
            Serial.print(dx);
            Serial.print(", ");
            Serial.println(dy);
        }
        for(; x < width; x++)
            maze[y][x] = 0;
        
        maze[0][0] = 2;
    }

    byte get(int x, int y) {
        return x < 0 || x >= width || y < 0 || y >= height || maze[y][x];
    }

    byte tree(int x, int y, byte depth, byte sides = 1, bool first = true) {
        if(x == width - 1 && y == height - 1) return sides;
        if (x < 0 || x >= width || y < 0 || y >= height || maze[y][x] == 1 || random(depth) == random(depth)) return sides;

        byte c = 0;

        byte lb[8] = {
            get(x - 1, y - 1),
            get(x    , y - 1),
            get(x + 1, y - 1),
            get(x + 1, y    ),
            get(x + 1, y + 1),
            get(x    , y + 1),
            get(x - 1, y + 1),
            get(x - 1, y    ),
        };

        bool b = lb[0];
        byte s = 0;
        for (bool nb : lb)
        {
            if (nb != b) c++;
            b = nb;
            s += nb;
        }
        Serial.println(c);
        if ((x == 0 || x == width - 1 || y == 0 || y == height - 1) && sides)
        {
            if ((c > 4 && !first) || (c > 2 && first)) return sides;
            sides--;
        }
        else
        {
            if (c > 2 || s > 2) return sides;
            if(first && s) sides = 0;
        }
        maze[y][x] = 1;
        tft_draw_square_maze(x, y, 1);
        sides = tree(x - 1, y, depth - 1, sides, false);
        sides = tree(x + 1, y, depth - 1, sides, false);
        sides = tree(x, y - 1, depth - 1, sides, false);
        sides = tree(x, y + 1, depth - 1, sides, false);

        return sides;
    }
    
    void generate1() {
        for (byte y = 0; y < height; y++) {
            for (byte x = 0; x < width; x++) {
                maze[y][x] = 0;
            }
        }

        for (byte i = 0; i < 4; i++)
            tree(0, random(height), 7);

        for (byte i = 0; i < 4; i++)
            tree(width - 1, random(height), 7);
        
        tree(random(width), random(height), 7);
        
        maze[0][0] = 2;
    }
}