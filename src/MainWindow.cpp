#include "MainWindow.h"

#include <QCheckBox>
#include <QComboBox>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QSlider>
#include <QVBoxLayout>

namespace {
QFrame *makePanel(const QString &title, QWidget *body) {
    auto *frame = new QFrame;
    frame->setObjectName("panel");

    auto *layout = new QVBoxLayout(frame);
    layout->setContentsMargins(16, 14, 16, 16);
    layout->setSpacing(12);

    auto *heading = new QLabel(title);
    heading->setObjectName("panelHeading");
    layout->addWidget(heading);
    layout->addWidget(body, 1);
    return frame;
}
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("LEGEND Studio");
    setMinimumSize(1100, 700);
    resize(1440, 900);

    auto *central = new QWidget;
    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(18, 16, 18, 16);
    root->setSpacing(14);

    auto *top = new QHBoxLayout;
    auto *brand = new QLabel("LEGEND <span style='color:#e34b55'>STUDIO</span>");
    brand->setTextFormat(Qt::RichText);
    brand->setObjectName("brand");

    auto *tagline = new QLabel("YOUR STREAM. YOUR CONTROL.");
    tagline->setObjectName("muted");

    auto *profileLabel = new QLabel("PROFILE");
    auto *profile = new QComboBox;
    profile->addItems({"Default Profile", "CS2", "Dead by Daylight", "PUBG"});
    profile->setMinimumWidth(190);

    auto *goLive = new QPushButton("●  GO LIVE");
    goLive->setObjectName("liveButton");

    top->addWidget(brand);
    top->addSpacing(12);
    top->addWidget(tagline);
    top->addStretch();
    top->addWidget(profileLabel);
    top->addWidget(profile);
    top->addWidget(goLive);
    root->addLayout(top);

    auto *grid = new QGridLayout;
    grid->setSpacing(14);

    auto *sceneBody = new QWidget;
    auto *sceneLayout = new QVBoxLayout(sceneBody);
    auto *scenes = new QListWidget;
    scenes->addItems({"Starting Soon", "Gameplay", "Just Chatting", "BRB", "Ending"});
    scenes->setCurrentRow(1);
    sceneLayout->addWidget(scenes, 1);
    sceneLayout->addWidget(new QPushButton("+  Add Scene"));
    grid->addWidget(makePanel("SCENES", sceneBody), 0, 0);

    auto *previewBody = new QWidget;
    auto *previewLayout = new QVBoxLayout(previewBody);
    auto *preview = new QLabel(
        "LIVE PREVIEW\n\nGame capture preview will appear here after the media engine is integrated.");
    preview->setAlignment(Qt::AlignCenter);
    preview->setMinimumHeight(340);
    preview->setObjectName("preview");
    previewLayout->addWidget(preview, 1);
    auto *previewFooter = new QLabel("TARGET OUTPUT   1920 × 1080   •   60 FPS");
    previewFooter->setObjectName("muted");
    previewLayout->addWidget(previewFooter);
    grid->addWidget(makePanel("LIVE PREVIEW", previewBody), 0, 1, 1, 2);

    auto *destinationsBody = new QWidget;
    auto *destinationsLayout = new QVBoxLayout(destinationsBody);
    for (const QString &name : {"TikTok", "Twitch", "Kick"}) {
        auto *row = new QHBoxLayout;
        row->addWidget(new QCheckBox(name));
        row->addStretch();
        auto *state = new QLabel("Not configured");
        state->setObjectName("muted");
        row->addWidget(state);
        destinationsLayout->addLayout(row);
    }
    destinationsLayout->addStretch();
    grid->addWidget(makePanel("BROADCAST DESTINATIONS", destinationsBody), 1, 0);

    auto *audioBody = new QWidget;
    auto *audioLayout = new QVBoxLayout(audioBody);
    for (const QString &name : {"Desktop Audio", "Microphone", "Discord", "Music"}) {
        auto *row = new QHBoxLayout;
        row->addWidget(new QLabel(name));
        auto *slider = new QSlider(Qt::Horizontal);
        slider->setRange(0, 100);
        slider->setValue(name == "Microphone" ? 78 : 65);
        auto *mute = new QPushButton("M");
        mute->setCheckable(true);
        mute->setMaximumWidth(36);
        row->addWidget(slider, 1);
        row->addWidget(mute);
        audioLayout->addLayout(row);
    }
    audioLayout->addStretch();
    grid->addWidget(makePanel("AUDIO MIXER", audioBody), 1, 1);

    auto *toolsBody = new QWidget;
    auto *toolsLayout = new QVBoxLayout(toolsBody);
    auto *replay = new QPushButton("Save Replay  •  60 sec");
    auto *record = new QPushButton("Start Recording");
    auto *health = new QLabel(
        "●  User interface loaded\n"
        "●  Media engine pending\n"
        "●  Streaming outputs pending");
    health->setObjectName("muted");
    toolsLayout->addWidget(replay);
    toolsLayout->addWidget(record);
    toolsLayout->addWidget(health);
    toolsLayout->addStretch();
    grid->addWidget(makePanel("TOOLS & STREAM HEALTH", toolsBody), 1, 2);

    grid->setColumnStretch(0, 2);
    grid->setColumnStretch(1, 4);
    grid->setColumnStretch(2, 3);
    grid->setRowStretch(0, 3);
    grid->setRowStretch(1, 2);
    root->addLayout(grid, 1);

    auto *footer = new QHBoxLayout;
    auto *offline = new QLabel("●  OFFLINE  |  LEGEND Studio 0.1.0");
    offline->setObjectName("muted");
    auto *metrics = new QLabel("CPU —   |   GPU —   |   DROPPED FRAMES —");
    metrics->setObjectName("muted");
    footer->addWidget(offline);
    footer->addStretch();
    footer->addWidget(metrics);
    root->addLayout(footer);

    const auto showPending = [this](const QString &feature) {
        QMessageBox::information(
            this,
            feature,
            "This control is part of the first interface milestone. "
            "The real media-engine function will be enabled in a later build.");
    };
    connect(goLive, &QPushButton::clicked, this, [showPending] { showPending("Broadcast"); });
    connect(replay, &QPushButton::clicked, this, [showPending] { showPending("Replay Buffer"); });
    connect(record, &QPushButton::clicked, this, [showPending] { showPending("Recording"); });

    setStyleSheet(R"(
        QMainWindow, QWidget {
            background: #101216;
            color: #edf0f4;
            font-family: "Segoe UI";
            font-size: 13px;
        }
        #brand { font-size: 25px; font-weight: 800; letter-spacing: 1px; }
        #muted { color: #89919e; }
        #panel { background: #191d24; border: 1px solid #292f39; border-radius: 12px; }
        #panelHeading { color: #aab2bf; font-size: 11px; font-weight: 700; letter-spacing: 1.5px; }
        #preview {
            background: #0b0d10; border: 1px dashed #414957; border-radius: 8px;
            color: #78818f; font-size: 15px;
        }
        QPushButton, QComboBox {
            background: #252b35; border: 1px solid #343d49; border-radius: 7px;
            padding: 9px 12px;
        }
        QPushButton:hover { background: #303846; }
        QPushButton:checked { background: #51282e; border-color: #e34b55; }
        #liveButton { background: #d84450; border: 0; color: white; font-weight: 800; padding: 10px 18px; }
        #liveButton:hover { background: #ee5662; }
        QListWidget { background: #12161c; border: 1px solid #2b323d; border-radius: 7px; padding: 5px; }
        QListWidget::item { padding: 11px; border-radius: 5px; }
        QListWidget::item:selected { background: #303946; border-left: 3px solid #e34b55; }
        QSlider::groove:horizontal { height: 5px; background: #343b46; border-radius: 2px; }
        QSlider::handle:horizontal { background: #e34b55; width: 13px; margin: -5px 0; border-radius: 6px; }
    )");

    setCentralWidget(central);
}
