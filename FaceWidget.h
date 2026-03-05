#ifndef FACEWIDGET_H
#define FACEWIDGET_H

#include <QWidget>
#include <QTimer>
#include <QVector>
#include <QPropertyAnimation>
#include <QAbstractAnimation>

struct Particle {
    double x, y, vx, vy;
    float life;
};

class FaceWidget : public QWidget {
    Q_OBJECT
    Q_PROPERTY(float emotionTransition READ getEmotionTransition WRITE setEmotionTransition)

public:
    enum Emotion { Happy, Sad, Thinking, Listening };
    explicit FaceWidget(QWidget *parent = nullptr);

    void setEmotion(Emotion e);
    void setMouthOpen(float v);
    void setMicLevel(float level);

    float getEmotionTransition() const { return emotionTransition; }
    void setEmotionTransition(float t) { emotionTransition = t; update(); }

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private:
    // Khai báo các hàm khởi tạo
    void setupBlinkAnimation();      // Sửa lỗi tại đây
    void initializeParticles();
    void updateParticles();

    // Các hàm vẽ hỗ trợ
    void drawEnhancedBackground(QPainter& p, int w, int h);
    void drawParticles(QPainter& p);
    void drawFaceGlow(QPainter& p, float size, const QColor& color);
    void drawEnhancedEyes(QPainter& p, float size, const QColor& accentColor);
    void drawEnhancedEyebrows(QPainter& p, float size);
    void drawEnhancedMouth(QPainter& p, float size, const QColor& accentColor);
    void drawEnhancedCheeks(QPainter& p, float size, const QColor& accentColor);
    void drawNose(QPainter& p, float size);
    void drawEyelashes(QPainter& p, float size, float x, float y, float eyeW);

    // Helper logic
    QColor getEmotionColor() const;
    void getEyeLookDirection(float& x, float& y) const;
    float getEmotionBrowOffset(bool isLeft) const;

    // Biến trạng thái
    float timeCounter = 0.0f;
    float emotionTransition = 1.0f;
    Emotion currentEmotion = Happy;
    Emotion previousEmotion = Happy;

    enum BlinkState { Idle, Closing, Opening } blinkState = Idle;
    QTimer blinkTimer, blinkAnimTimer;
    float blinkPhase = 1.0f;
    float mouthOpenTarget = 0.0f, currentMouthOpen = 0.0f;
    float micLevel = 0.0f, currentMicLevel = 0.0f;
    QVector<Particle> particles;
};

#endif
