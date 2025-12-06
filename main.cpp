#include <QApplication>
#include "Game.h"
#include "GUIManager.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    Game game;
    GUIManager gui(&game);
    gui.show();

    gui.loadInitialScreen();

    return app.exec();
}
