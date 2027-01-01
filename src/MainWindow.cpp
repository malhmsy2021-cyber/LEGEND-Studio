#include "MainWindow.h"

#include <QCheckBox>
#include <QComboBox>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QListWidget>
#include <QLineEdit>
#include <QMessageBox>
#include <QProgressBar>
#include <QPushButton>
#include <QSettings>
#include <QSlider>
#include <QVBoxLayout>

namespace {
QLabel *muted(const QString &text) {
    auto *label = new QLabel(text);
    label->setObjectName("muted");
    return label;
}
QFrame *panel(const QString &title, QWidget *content, const QString &right = {}) {
    auto *frame = new QFrame;
    frame->setObjectName("panel");
    auto *layout = new QVBoxLayout(frame);
    layout->setContentsMargins(17, 15, 17, 17);
    layout->setSpacing(12);
    auto *head = new QHBoxLayout;
    auto *name = new QLabel(title);
    name->setObjectName("panelTitle");
    head->addWidget(name);
    head->addStretch();
    if (!right.isEmpty()) head->addWidget(muted(right));
    layout->addLayout(head);
    layout->addWidget(content, 1);
    return frame;
}
QPushButton *navButton(const QString &text, bool active = false) {
    auto *b = new QPushButton(text);
    b->setObjectName(active ? "navActive" : "navButton");
    b->setMinimumHeight(42);
    b->setCursor(Qt::PointingHandCursor);
    return b;
}
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("LEGEND Studio");
    setMinimumSize(1180, 760);
    resize(1500, 940);

    auto *central = new QWidget;
    central->setObjectName("appRoot");
    auto *outer = new QHBoxLayout(central);
    outer->setContentsMargins(12, 12, 12, 12);
    outer->setSpacing(12);

    // Left navigation rail
    auto *rail = new QFrame;
    rail->setObjectName("rail");
    rail->setFixedWidth(206);
    auto *railLayout = new QVBoxLayout(rail);
    railLayout->setContentsMargins(14, 18, 14, 16);
    railLayout->setSpacing(9);

    auto *logo = new QLabel("L<span style='color:#f0525f'>.</span>");
    logo->setTextFormat(Qt::RichText);
    logo->setObjectName("logoMark");
    auto *brand = new QLabel("LEGEND<br/><span style='color:#f0525f'>STUDIO</span>");
    brand->setTextFormat(Qt::RichText);
    brand->setObjectName("railBrand");
    railLayout->addWidget(logo, 0, Qt::AlignHCenter);
    railLayout->addWidget(brand, 0, Qt::AlignHCenter);
    railLayout->addSpacing(24);
    railLayout->addWidget(muted("WORKSPACE"));
    auto *studioNav = navButton("◈   Studio", true);
    auto *scenesNav = navButton("▣   Scenes");
    auto *audioNav = navButton("♫   Audio Mixer");
    auto *alertsNav = navButton("✦   Alerts");
    auto *clipsNav = navButton("◷   Replay & Clips");
    railLayout->addWidget(studioNav);
    railLayout->addWidget(scenesNav);
    railLayout->addWidget(audioNav);
    railLayout->addWidget(alertsNav);
    railLayout->addWidget(clipsNav);
    railLayout->addSpacing(16);
    railLayout->addWidget(muted("SYSTEM"));
    railLayout->addWidget(navButton("⚙   Settings"));
    railLayout->addWidget(navButton("◉   Stream Health"));
    railLayout->addStretch();
    auto *account = new QFrame;
    account->setObjectName("accountCard");
    auto *accountLayout = new QVBoxLayout(account);
    accountLayout->setContentsMargins(11, 11, 11, 11);
    auto *accountName = new QLabel("LEGEND");
    accountName->setObjectName("accountName");
    accountLayout->addWidget(accountName);
    accountLayout->addWidget(muted("Creator workspace"));
    railLayout->addWidget(account);

    // Main content
    auto *main = new QWidget;
    auto *mainLayout = new QVBoxLayout(main);
    mainLayout->setContentsMargins(4, 4, 4, 4);
    mainLayout->setSpacing(14);

    auto *top = new QHBoxLayout;
    auto *pageTitle = new QLabel("Studio");
    pageTitle->setObjectName("pageTitle");
    auto *subtitle = muted("Control room  /  Your stream, your rules.");
    auto *titleStack = new QVBoxLayout;
    titleStack->setSpacing(2);
    titleStack->addWidget(pageTitle);
    titleStack->addWidget(subtitle);
    top->addLayout(titleStack);
    top->addStretch();

    auto *profile = new QComboBox;
    profile->addItems({"Default Profile", "CS2", "Dead by Daylight", "PUBG"});
    profile->setMinimumWidth(190);
    profile->setMinimumHeight(40);
    top->addWidget(muted("PROFILE"));
    top->addWidget(profile);
    auto *goLive = new QPushButton("●   GO LIVE");
    goLive->setObjectName("liveButton");
    goLive->setMinimumHeight(42);
    goLive->setMinimumWidth(126);
    top->addWidget(goLive);
    mainLayout->addLayout(top);

    auto *stats = new QHBoxLayout;
    stats->setSpacing(10);
    const auto statCard = [](const QString &label, const QString &value, const QString &hint) {
        auto *w = new QFrame;
        w->setObjectName("statCard");
        auto *l = new QVBoxLayout(w);
        l->setContentsMargins(14, 11, 14, 11);
        l->setSpacing(3);
        l->addWidget(muted(label));
        auto *v = new QLabel(value);
        v->setObjectName("statValue");
        l->addWidget(v);
        l->addWidget(muted(hint));
        return w;
    };
    stats->addWidget(statCard("STREAM STATUS", "OFFLINE", "Ready when you are"));
    stats->addWidget(statCard("TARGET OUTPUT", "1080p  ·  60 FPS", "Performance target"));
    stats->addWidget(statCard("ENCODER", "NVIDIA NVENC", "RTX 4060 · planned"));
    stats->addWidget(statCard("DROPPED FRAMES", "—", "Available after engine link"));
    mainLayout->addLayout(stats);

    auto *content = new QGridLayout;
    content->setSpacing(12);

    // Scenes
    auto *sceneBody = new QWidget;
    auto *sceneLayout = new QVBoxLayout(sceneBody);
    sceneLayout->setContentsMargins(0,0,0,0);
    auto *scenes = new QListWidget;
    scenes->addItems({"Starting Soon", "Gameplay", "Just Chatting", "BRB", "Ending"});
    scenes->setCurrentRow(1);
    sceneLayout->addWidget(scenes, 1);
    auto *sceneButtons = new QHBoxLayout;
    auto *addScene = new QPushButton("+ Add");
    auto *removeScene = new QPushButton("Remove");
    sceneButtons->addWidget(addScene);
    sceneButtons->addWidget(removeScene);
    sceneLayout->addLayout(sceneButtons);
    content->addWidget(panel("SCENE COLLECTION", sceneBody, "5 scenes"), 0, 0, 2, 1);

    const auto profileKey = [profile]() { return profile->currentText().replace("/", "_"); };
    const auto saveScenes = [scenes, profileKey]() {
        QSettings settings("LEGEND", "Studio");
        QStringList names;
        for (int i=0; i<scenes->count(); ++i) names << scenes->item(i)->text();
        settings.setValue("profiles/" + profileKey() + "/scenes", names);
        settings.setValue("profiles/" + profileKey() + "/selected", scenes->currentRow());
    };
    const auto loadScenes = [scenes, profileKey]() {
        QSettings settings("LEGEND", "Studio");
        const QStringList defaults = {"Starting Soon", "Gameplay", "Just Chatting", "BRB", "Ending"};
        const auto names = settings.value("profiles/" + profileKey() + "/scenes", defaults).toStringList();
        scenes->clear();
        scenes->addItems(names);
        if (scenes->count()) scenes->setCurrentRow(qBound(0, settings.value("profiles/" + profileKey() + "/selected", 1).toInt(), scenes->count()-1));
    };
    loadScenes();
    connect(profile, &QComboBox::currentTextChanged, central, [saveScenes, loadScenes]() { saveScenes(); loadScenes(); });
    connect(addScene, &QPushButton::clicked, central, [scenes, saveScenes]() {
        bool ok=false;
        const auto name=QInputDialog::getText(nullptr,"Create scene","Scene name:",QLineEdit::Normal,{},&ok).trimmed();
        if(ok && !name.isEmpty()) { scenes->addItem(name); scenes->setCurrentRow(scenes->count()-1); saveScenes(); }
    });
    connect(removeScene, &QPushButton::clicked, central, [scenes, saveScenes]() {
        if(scenes->currentRow()<0) return;
        delete scenes->takeItem(scenes->currentRow());
        if(scenes->count()) scenes->setCurrentRow(0);
        saveScenes();
    });

    // Preview
    auto *previewBody = new QWidget;
    auto *previewLayout = new QVBoxLayout(previewBody);
    previewLayout->setContentsMargins(0,0,0,0);
    auto *preview = new QLabel("◉\n\nPREVIEW STANDBY\n\nYour game capture will appear here when the media engine is connected.");
    preview->setAlignment(Qt::AlignCenter);
    preview->setObjectName("preview");
    preview->setMinimumHeight(345);
    previewLayout->addWidget(preview, 1);
    auto *previewBottom = new QHBoxLayout;
    previewBottom->addWidget(muted("CANVAS  1920 × 1080"));
    previewBottom->addStretch();
    previewBottom->addWidget(muted("60 FPS TARGET"));
    previewLayout->addLayout(previewBottom);
    content->addWidget(panel("PROGRAM MONITOR", previewBody, "LIVE OUTPUT"), 0, 1, 2, 2);

    // Destinations
    auto *destBody = new QWidget;
    auto *destLayout = new QVBoxLayout(destBody);
    destLayout->setContentsMargins(0,0,0,0);
    for(const QString &name : {"TikTok LIVE","Twitch","Kick"}) {
        auto *row = new QFrame;
        row->setObjectName("destinationRow");
        auto *r = new QHBoxLayout(row);
        r->setContentsMargins(10,8,10,8);
        auto *check = new QCheckBox(name);
        r->addWidget(check);
        r->addStretch();
        r->addWidget(muted("NOT CONNECTED"));
        destLayout->addWidget(row);
    }
    destLayout->addStretch();
    content->addWidget(panel("BROADCAST CHANNELS", destBody, "MULTI-STREAM"), 2, 0);

    // Audio
    auto *audioBody = new QWidget;
    auto *audioLayout = new QVBoxLayout(audioBody);
    audioLayout->setContentsMargins(0,0,0,0);
    for(const QString &name : {"Desktop Audio","Microphone","Discord","Music"}) {
        auto *row = new QHBoxLayout;
        auto *label = new QLabel(name);
        label->setMinimumWidth(112);
        auto *slider = new QSlider(Qt::Horizontal);
        slider->setRange(0,100);
        slider->setValue(name=="Microphone" ? 78 : 65);
        auto *mute = new QPushButton("MUTE");
        mute->setCheckable(true);
        mute->setObjectName("muteButton");
        row->addWidget(label);
        row->addWidget(slider,1);
        row->addWidget(mute);
        audioLayout->addLayout(row);
    }
    audioLayout->addStretch();
    content->addWidget(panel("AUDIO MIXER", audioBody, "4 SOURCES"), 2, 1);

    // Tools / status
    auto *toolsBody = new QWidget;
    auto *toolsLayout = new QVBoxLayout(toolsBody);
    toolsLayout->setContentsMargins(0,0,0,0);
    auto *replay = new QPushButton("◷   SAVE REPLAY  ·  60 SEC");
    auto *record = new QPushButton("●   START RECORDING");
    toolsLayout->addWidget(replay);
    toolsLayout->addWidget(record);
    toolsLayout->addSpacing(4);
    toolsLayout->addWidget(muted("ENGINE INTEGRATION"));
    auto *progress = new QProgressBar;
    progress->setRange(0,100);
    progress->setValue(15);
    progress->setTextVisible(false);
    progress->setFixedHeight(6);
    toolsLayout->addWidget(progress);
    toolsLayout->addWidget(muted("Interface ready · Capture and outputs pending"));
    toolsLayout->addStretch();
    content->addWidget(panel("QUICK ACTIONS", toolsBody), 2, 2);

    content->setColumnStretch(0, 2);
    content->setColumnStretch(1, 3);
    content->setColumnStretch(2, 3);
    content->setRowStretch(0, 3);
    content->setRowStretch(2, 2);
    mainLayout->addLayout(content,1);

    auto *footer = new QHBoxLayout;
    footer->addWidget(muted("LEGEND STUDIO  /  BUILD 0.2.0"));
    footer->addStretch();
    footer->addWidget(muted("LOCAL PROFILE STORAGE  ·  WINDOWS x64"));
    mainLayout->addLayout(footer);

    const auto pending = [this](const QString &feature) {
        QMessageBox::information(this, feature,
            "This feature is visible in the current interface milestone. "
            "The real capture / encoder / output engine is not connected yet.");
    };
    connect(goLive,&QPushButton::clicked,this,[pending]{pending("Live broadcast");});
    connect(replay,&QPushButton::clicked,this,[pending]{pending("Replay buffer");});
    connect(record,&QPushButton::clicked,this,[pending]{pending("Recording");});

    outer->addWidget(rail);
    outer->addWidget(main,1);

    setStyleSheet(R"(
      QMainWindow, QWidget#appRoot { background:#0b0d11; color:#eef1f6; font-family:"Segoe UI"; font-size:12px; }
      QFrame#rail { background:#12151b; border:1px solid #202630; border-radius:15px; }
      #logoMark { font-size:42px; font-weight:900; color:#f5f6f8; }
      #railBrand { font-size:17px; font-weight:900; letter-spacing:2px; line-height:1.2; }
      #muted { color:#788391; font-size:10px; font-weight:600; letter-spacing:0.5px; }
      #navButton, #navActive { text-align:left; padding:10px 12px; border-radius:8px; border:1px solid transparent; font-weight:600; }
      #navButton { color:#9aa4b1; background:transparent; }
      #navButton:hover { background:#1b212a; color:#fff; }
      #navActive { background:#2a171c; color:#ff6974; border:1px solid #4b242b; }
      #accountCard { background:#1a2029; border:1px solid #2a333f; border-radius:9px; }
      #accountName { font-weight:800; letter-spacing:1px; }
      #pageTitle { font-size:25px; font-weight:800; }
      #statCard { background:#151a22; border:1px solid #252d38; border-radius:10px; }
      #statValue { font-size:17px; font-weight:800; color:#f2f4f7; }
      #panel { background:#141920; border:1px solid #252e39; border-radius:12px; }
      #panelTitle { color:#dce1e8; font-size:11px; font-weight:800; letter-spacing:1.3px; }
      #preview { background:#080a0e; border:1px dashed #35404d; border-radius:8px; color:#8792a0; font-size:13px; font-weight:700; }
      #destinationRow { background:#1a2029; border:1px solid #28313d; border-radius:7px; }
      QPushButton, QComboBox { background:#202732; color:#e9edf2; border:1px solid #303b49; border-radius:7px; padding:9px 11px; font-weight:700; }
      QPushButton:hover, QComboBox:hover { background:#2a3441; border-color:#475466; }
      #liveButton { background:#e44855; color:white; border:0; font-weight:900; padding:10px 17px; }
      #liveButton:hover { background:#f35a66; }
      #muteButton { font-size:9px; padding:6px 8px; }
      #muteButton:checked { background:#57242c; border-color:#e44855; color:#ff8d96; }
      QListWidget { background:#0e1218; border:1px solid #27313d; border-radius:8px; padding:5px; outline:0; }
      QListWidget::item { padding:12px 10px; margin:2px; border-radius:6px; color:#aeb7c3; }
      QListWidget::item:selected { background:#2b1b21; color:#ff7781; border-left:3px solid #e44855; }
      QSlider::groove:horizontal { height:4px; background:#303a47; border-radius:2px; }
      QSlider::handle:horizontal { background:#f0525f; width:12px; margin:-5px 0; border-radius:6px; }
      QProgressBar { background:#29313c; border:0; border-radius:3px; }
      QProgressBar::chunk { background:#e44855; border-radius:3px; }
      QCheckBox { spacing:8px; font-weight:700; }
      QCheckBox::indicator { width:15px; height:15px; }
    )");

    setCentralWidget(central);
}
