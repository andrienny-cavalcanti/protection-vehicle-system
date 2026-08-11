#include <QApplication>

#include "vehicle_window.hpp"

int main(int argc, char* argv[]) {
    QApplication application(argc, argv);

    vehicle_window window;
    window.show();

    return application.exec();
}
