#include <QApplication>
#include <QTimer>
#include "FaceWidget.h"
#include <cmath>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    FaceWidget face;
    face.showFullScreen();

    // Demo: fake talking (sine wave)
    QTimer timer;
    QObject::connect(&timer, &QTimer::timeout, [&face]() {
        static float t = 0;
        t += 0.15f;
        face.setMouthOpen((std::sin(t) + 1.0f) * 0.5f);
    });
    timer.start(30);

    return a.exec();
}
