#ifndef GAMESERIALIZER_H
#define GAMESERIALIZER_H

#include <string>

class GameController;

class GameSerializer {
public:
    GameSerializer() = default;

    bool save(
        const GameController& game,
        const std::string& filename
    );

    bool load(
        GameController& game,
        const std::string& filename
    );
};

#endif
