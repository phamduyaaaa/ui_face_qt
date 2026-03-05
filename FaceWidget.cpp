#include "FaceWidget.h"
#include <QPainter>
#include <QKeyEvent>
#include <QApplication>
#include <QtMath>
#include <QRandomGenerator>
#include <QPainterPath>
#include <QEasingCurve>

FaceWidget::FaceWidget(QWidget *parent) : QWidget(parent) {
    setMinimumSize(800, 600);
    setFocusPolicy(Qt::StrongFocus);

    QTimer *animTimer = new QTimer(this);
    connect(animTimer, &QTimer::timeout, this, [this]() {
        timeCounter += 0.016f;
        updateParticles();
        update();
    });
    animTimer->start(16);

    setupBlinkAnimation();
    initializeParticles();
}

void FaceWidget::setupBlinkAnimation() {
    blinkTimer.setSingleShot(true);
    connect(&blinkTimer, &QTimer::timeout, this, [this]() {
        blinkState = Closing;
        blinkAnimTimer.start(10);
    });
    blinkTimer.start(3000);

    connect(&blinkAnimTimer, &QTimer::timeout, this, [this]() {
        if (blinkState == Closing) {
            blinkPhase -= 0.15f;
            if (blinkPhase <= 0.0f) {
                blinkPhase = 0.0f; blinkState = Opening;
                blinkAnimTimer.setInterval(15);
            }
        } else if (blinkState == Opening) {
            blinkPhase += 0.1f;
            if (blinkPhase >= 1.0f) {
                blinkPhase = 1.0f; blinkState = Idle;
                blinkAnimTimer.stop();
                blinkTimer.start(QRandomGenerator::global()->bounded(2000, 6000));
            }
        }
    });
}

void FaceWidget::setEmotion(Emotion e) {
    if (currentEmotion != e) {
        previousEmotion = currentEmotion;
        currentEmotion = e;
        emotionTransition = 0.0f;
        QPropertyAnimation *anim = new QPropertyAnimation(this, "emotionTransition");
        anim->setDuration(500);
        anim->setStartValue(0.0f);
        anim->setEndValue(1.0f);
        anim->setEasingCurve(QEasingCurve::OutBack);
        anim->start(QAbstractAnimation::DeleteWhenStopped);
    }
}

void FaceWidget::setMouthOpen(float v) { mouthOpenTarget = qBound(0.0f, v, 1.0f); }
void FaceWidget::setMicLevel(float level) { micLevel = qBound(0.0f, level, 1.0f); }

void FaceWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    currentMouthOpen += (mouthOpenTarget - currentMouthOpen) * 0.12f;
    currentMicLevel += (micLevel - currentMicLevel) * 0.15f;

    int w = width(), h = height();
    float size = qMin(w, h) * 0.8f;
    QColor accentColor = getEmotionColor();

    drawEnhancedBackground(p, w, h);
    drawParticles(p);

    p.save();
    float floatingY = qSin(timeCounter * 1.5f) * 8.0f;
    p.translate(w/2.0f, h/2.0f + floatingY);
    p.rotate(qCos(timeCounter * 0.6f) * 1.5f);

    drawFaceGlow(p, size, accentColor);
    drawEnhancedEyes(p, size, accentColor);
    drawEnhancedEyebrows(p, size);
    drawEnhancedMouth(p, size, accentColor);
    drawEnhancedCheeks(p, size, accentColor);
    drawNose(p, size);
    p.restore();
}

void FaceWidget::drawEnhancedMouth(QPainter& p, float size, const QColor& accentColor) {
    p.save();
    float mouthW = size * 0.22f, mouthY = size * 0.18f;

    if (currentEmotion == Listening) {
        auto drawSiriWave = [&](float speed, float amp, QColor col, float phase) {
            QPainterPath path;
            path.moveTo(-mouthW, mouthY);
            for (float i = -mouthW; i <= mouthW; i += 3) {
                float norm = i / mouthW;
                float envelope = qExp(-4.5f * norm * norm); // Gaussian envelope
                float y = qSin(i * 0.08f + timeCounter * speed + phase) * (size * 0.12f * currentMicLevel * amp * envelope);
                path.lineTo(i, mouthY + y);
            }
            p.setPen(QPen(col, 4, Qt::SolidLine, Qt::RoundCap));
            p.setBrush(Qt::NoBrush);
            p.drawPath(path);
        };
        drawSiriWave(10.0f, 1.0f, accentColor, 0);
        drawSiriWave(-7.0f, 0.6f, accentColor.darker(150), 2.0f);
    } else {
        float hOp = size * 0.15f * currentMouthOpen + (currentEmotion == Happy ? 10 : 2);
        QColor lipColor = (currentEmotion == Sad) ? QColor("#5D2E46") : QColor("#F72585");
        QPainterPath mPath;
        mPath.moveTo(-mouthW/2, mouthY);
        float smile = (currentEmotion == Sad ? -hOp : (currentEmotion == Happy ? hOp : 2));
        mPath.cubicTo(-mouthW/4, mouthY + smile, mouthW/4, mouthY + smile, mouthW/2, mouthY);

        if (currentMouthOpen > 0.1f) {
            mPath.cubicTo(mouthW/4, mouthY - 5, -mouthW/4, mouthY - 5, -mouthW/2, mouthY);
            QLinearGradient mG(0, mouthY, 0, mouthY + hOp);
            mG.setColorAt(0, lipColor.darker(250));
            mG.setColorAt(1, lipColor);
            p.setBrush(mG); p.setPen(Qt::NoPen);
        } else {
            p.setPen(QPen(lipColor, 5, Qt::SolidLine, Qt::RoundCap));
            p.setBrush(Qt::NoBrush);
        }
        p.drawPath(mPath);
    }
    p.restore();
}

void FaceWidget::drawEnhancedEyes(QPainter& p, float size, const QColor& accentColor) {
    float eyeW = size * 0.18f, eyeH = size * 0.18f;
    float eyeDX = size * 0.22f, eyeY = -size * 0.08f;

    auto drawEye = [&](float x) {
        p.save();
        QPainterPath clip; clip.addEllipse(x - eyeW/2, eyeY - eyeH/2, eyeW, eyeH);
        p.setClipPath(clip);
        p.setBrush(Qt::white); p.setPen(Qt::NoPen);
        p.drawEllipse(x - eyeW/2, eyeY - eyeH/2, eyeW, eyeH);

        float lx, ly; getEyeLookDirection(lx, ly);
        lx += qCos(timeCounter * 5.0f) * 1.5f; // Saccades (mắt rung nhẹ)
        ly += qSin(timeCounter * 4.0f) * 1.0f;

        float irisS = eyeW * 0.75f;
        QRadialGradient iris(x + lx, eyeY + ly, irisS/2);
        iris.setColorAt(0, accentColor.lighter(130));
        iris.setColorAt(1, accentColor.darker(200));
        p.setBrush(iris); p.drawEllipse(x - irisS/2 + lx, eyeY - irisS/2 + ly, irisS, irisS);

        if (currentEmotion == Thinking) {
            p.setPen(QPen(QColor(255,255,255,100), 2, Qt::DashLine));
            p.save(); p.translate(x + lx, eyeY + ly); p.rotate(timeCounter * 120);
            p.drawEllipse(QPointF(0,0), irisS * 0.35f, irisS * 0.35f);
            p.restore();
        }

        p.setBrush(QColor("#0A0A0A")); p.drawEllipse(x - irisS*0.15f + lx, eyeY - irisS*0.15f + ly, irisS*0.3f, irisS*0.3f);
        p.setBrush(QColor(255,255,255,200)); p.drawEllipse(x - 22 + lx, eyeY - 22 + ly, 15, 15);

        if (blinkPhase < 1.0f) {
            p.setBrush(accentColor.darker(300));
            p.drawRect(x - eyeW, eyeY - eyeH/2, eyeW*2, eyeH * (1.0f - blinkPhase));
        }
        p.restore();
        drawEyelashes(p, size, x, eyeY, eyeW);
    };
    drawEye(-eyeDX); drawEye(eyeDX);
}

void FaceWidget::initializeParticles() {
    for(int i=0; i<40; ++i) particles.append({(double)QRandomGenerator::global()->bounded(800), (double)QRandomGenerator::global()->bounded(600), (QRandomGenerator::global()->generateDouble()-0.5)*1.5, (QRandomGenerator::global()->generateDouble()-0.5)*1.5, 1.0f});
}

void FaceWidget::updateParticles() {
    for(auto &p : particles) {
        p.x += p.vx; p.y += p.vy; p.life -= 0.005f;
        if(p.life <= 0) { p.life = 1.0f; p.x = QRandomGenerator::global()->bounded(width()); p.y = QRandomGenerator::global()->bounded(height()); }
    }
}

void FaceWidget::drawParticles(QPainter& p) {
    for(auto &part : particles) {
        p.setBrush(QColor(255,255,255, part.life * 120)); p.setPen(Qt::NoPen);
        p.drawEllipse(part.x, part.y, 2, 2);
    }
}

void FaceWidget::drawEnhancedBackground(QPainter& p, int w, int h) {
    QRadialGradient g(w/2, h/2, w);
    g.setColorAt(0, getEmotionColor().darker(450)); g.setColorAt(1, Qt::black);
    p.fillRect(rect(), g);
}

void FaceWidget::drawFaceGlow(QPainter& p, float s, const QColor& c) {
    QRadialGradient g(0,0, s); g.setColorAt(0, QColor(c.red(), c.green(), c.blue(), 40)); g.setColorAt(0.7, Qt::transparent);
    p.setBrush(g); p.setPen(Qt::NoPen); p.drawEllipse(-s, -s, s*2, s*2);
}

void FaceWidget::drawEnhancedEyebrows(QPainter& p, float size) {
    auto drawB = [&](float x, bool left) {
        p.save();
        float off = getEmotionBrowOffset(left);
        p.setPen(QPen(getEmotionColor().darker(250), 6, Qt::SolidLine, Qt::RoundCap));
        float angle = (currentEmotion == Thinking) ? (left ? -15 : 10) : (currentEmotion == Sad ? (left ? 20 : -20) : 0);
        p.translate(x, -size * 0.22f + off); p.rotate(angle);
        p.drawLine(-30, 0, 30, 0);
        p.restore();
    };
    drawB(-size * 0.22f, true); drawB(size * 0.22f, false);
}

void FaceWidget::getEyeLookDirection(float& x, float& y) const {
    x = 0; y = 0;
    if (currentEmotion == Thinking) { x = 14; y = -14; }
    else if (currentEmotion == Sad) { y = 12; }
}

float FaceWidget::getEmotionBrowOffset(bool left) const {
    if (currentEmotion == Thinking) return left ? -20 : 5;
    if (currentEmotion == Sad) return 15;
    return -5;
}

QColor FaceWidget::getEmotionColor() const {
    if (currentEmotion == Happy) return QColor("#FFD93D");
    if (currentEmotion == Sad) return QColor("#6C5CE7");
    if (currentEmotion == Thinking) return QColor("#00CEC9");
    return QColor("#00FFCC");
}

void FaceWidget::drawEyelashes(QPainter& p, float size, float x, float y, float eyeW) {
    if (blinkPhase < 0.5f) return;
    p.setPen(QPen(getEmotionColor().darker(300), 2.5f, Qt::SolidLine, Qt::RoundCap));
    float side = (x > 0) ? 1 : -1;
    for(int i=0; i<3; ++i) {
        p.save(); p.translate(x + (eyeW/2 * side), y - 10); p.rotate(i*15*side);
        p.drawLine(0, 0, 10*side, -5); p.restore();
    }
}

void FaceWidget::drawNose(QPainter& p, float s) { p.setPen(QPen(QColor(0,0,0,60), 3)); p.drawLine(0, 0, 0, 8); }
void FaceWidget::drawEnhancedCheeks(QPainter& p, float s, const QColor& c) {
    if (currentEmotion != Happy) return;
    p.setBrush(QColor(c.red(), c.green(), c.blue(), 60)); p.drawEllipse(-s*0.3f, s*0.05f, s*0.12f, s*0.06f); p.drawEllipse(s*0.3f - s*0.12f, s*0.05f, s*0.12f, s*0.06f);
}

void FaceWidget::keyPressEvent(QKeyEvent *e) {
    if(e->key() == Qt::Key_1) setEmotion(Happy);
    if(e->key() == Qt::Key_2) setEmotion(Sad);
    if(e->key() == Qt::Key_3) setEmotion(Thinking);
    if(e->key() == Qt::Key_4) setEmotion(Listening);
    if(e->key() == Qt::Key_Escape) qApp->quit();
}
