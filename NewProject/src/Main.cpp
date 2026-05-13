#include "Core/Application.h"


int main(int argc, char* argv[]) {
    Application app;

    if (!app.Init()) return -1;

    app.Run();
    return 0;
}