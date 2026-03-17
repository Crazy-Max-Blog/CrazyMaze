#pragma once

#include <MIDIPlayer.h>
#include <MIDIReader.h>

#include "audio.h"

namespace buzzer
{
    MIDIPlayer *players_arr[] = {
        new MIDIPlayerSoft(D3),
    };
    MIDIPlayerMulti players(players_arr, sizeof(players_arr) / sizeof(players_arr[0]));

    MIDIReader mario_reader(&players, mario, mario_size);
    MIDIReader mario_game_end_reader(&players, mario_game_end, mario_game_end_size);

    MIDIReader doom_reader(&players, doom, doom_size);

    MIDIReader *background_reader = &mario_reader;

    void init()
    {
        background_reader->start();
    }

    void tick()
    {
        if (background_reader->tick())
            background_reader->start();
        mario_game_end_reader.tick();
    }

    void set(byte ind)
    {
        switch (ind)
        {
        case 0:
            background_reader = &mario_reader;
            break;

        case 1:
            background_reader = &doom_reader;
            break;

        default:
            break;
        }
    }
}