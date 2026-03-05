# 🤖 UI Face Robot (Qt5)

Lightweight animated robot face built with **Qt5** for robot interaction and expression display.

This project provides a simple UI system for displaying robot emotions using animated GIF expressions.  
It can be used for robot head displays, interactive kiosks, or HMI systems.

---

# 🎬 Expressions Preview

| 1 | 2 | 3 | 4 |
|------|------|------|------|
| <img src="https://raw.githubusercontent.com/phamduyaaaa/ui_face_qt/main/gif/happy_1.gif" width="180"/> | <img src="https://raw.githubusercontent.com/phamduyaaaa/ui_face_qt/main/gif/sad_2.gif" width="180"/> | <img src="https://raw.githubusercontent.com/phamduyaaaa/ui_face_qt/main/gif/thinking_3.gif" width="180"/> | <img src="https://raw.githubusercontent.com/phamduyaaaa/ui_face_qt/main/gif/listening_4.gif" width="180"/> |
| **Happy** | **Sad** | **Thinking** | **Listening** |

---

# ✨ Features

- Animated robot face using **GIF expressions**
- Lightweight **Qt5 UI**
- Easy to integrate with robot systems
- Suitable for **robot head display / HMI**
- Simple architecture and easy to extend

---

# 📁 Project Structure

```
ui_face_qt
├── gif
│   ├── happy_1.gif
│   ├── sad_2.gif
│   ├── thinking_3.gif
│   └── listening_4.gif
├── src
├── CMakeLists.txt
└── README.md
```

---

# ⚙️ Requirements

- Qt5
- C++17
- Linux / Ubuntu (recommended)

Install Qt (Ubuntu example):

```
sudo apt install qtbase5-dev qt5-qmake
```

---

# 🚀 Build & Run

Clone the repository:

```
git clone https://github.com/phamduyaaaa/ui_face_qt.git
cd ui_face_qt
```

Build the project:

```
mkdir build
cd build
cmake ..
make
```

Run:

```
./ui_face_qt
```

---

# 🧠 Example: Load GIF Expression in Qt

```cpp
QMovie *movie = new QMovie("gif/happy_1.gif");
ui->faceLabel->setMovie(movie);
movie->start();
```

You can change expressions dynamically:

```cpp
setEmotion("happy"); // 1
setEmotion("sad"); // 2
setEmotion("thinking"); // 3
setEmotion("listening"); // 4
```

---
