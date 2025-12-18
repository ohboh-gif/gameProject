#include "game.h"

int main(int argc, char* argv[]) {
    Game game;
    
    game.init("MyGame");
    game.run();
    game.clean();

    return 0;
}
