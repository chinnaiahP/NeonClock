#include "mainwindow.h"
#include <QVBoxLayout>
#include <QDateTime>
#include <QDebug>
#include <QCompleter>
#include <QCloseEvent>
#include <QAction>
#include <QMenu>
#include <QApplication>
#include <QDialog>
#include <QGridLayout>
#include <QPushButton>
#include <QWidgetAction>
#include <QHBoxLayout>
#include <QListView>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();

    connect(timer, &QTimer::timeout, this, &MainWindow::updateClock);
    connect(timezoneComboBox, &QComboBox::currentTextChanged, this, &MainWindow::onTimeZoneChanged);

    timer->start(1000); // update every second
    updateClock();      // initial call
    this->setFixedSize(400, 100);
    trayIcon = new QSystemTrayIcon(this);

    trayIcon->setIcon(QIcon(":/images/neon_clock.png"));
    trayIcon->setToolTip("Neon Clock");

    QMenu *menu = new QMenu(this);

    QAction *showAction = new QAction("Show", this);
    QAction *exitAction = new QAction("Exit", this);

    menu->addAction(showAction);
    menu->addSeparator();
    menu->addAction(exitAction);

    trayIcon->setContextMenu(menu);

    trayIcon->show();
    connect(trayIcon, &QSystemTrayIcon::activated,
            this,
            [this](QSystemTrayIcon::ActivationReason reason)
    {
        if (reason == QSystemTrayIcon::Trigger)
        {
            this->showNormal();
            this->raise();
            this->activateWindow();
        }
    });
    connect(showAction, &QAction::triggered, this, [this]()
    {
        this->showNormal();
        this->raise();
        this->activateWindow();
    });
    connect(exitAction, &QAction::triggered,
            QApplication::instance(),
            &QApplication::quit);
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI()
{
    QWidget *central = new QWidget(this);

    // Main Vertical Layout
    QVBoxLayout *mainLayout =
        new QVBoxLayout(central);

    // Top Horizontal Layout
    QHBoxLayout *topLayout =
        new QHBoxLayout();

    // =========================
    // CLOCK LABEL
    // =========================

    clockLabel = new QLabel("00:00:00", this);

    clockLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

    clockLabel->setStyleSheet(
        "QLabel { "
        "font-size: 60px; "
        "color: #39FF14; "
        "font-family: 'Courier'; "
        "font-weight: bold;"
        "}"
    );

    applyNeonEffect(clockLabel);

    // =========================
    // DATE LABEL
    // =========================

    dateLabel = new QLabel("22 Aug 2026", this);

    dateLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    dateLabel->setStyleSheet(
                "QLabel { "
                "font-size: 60px; "
                "color: #39FF14; "
                "font-family: 'Courier'; "
                "font-weight: bold;"
                "}"
    );

    applyNeonEffect(dateLabel);

    // =========================
    // ADD CLOCK + DATE
    // =========================

    topLayout->addWidget(clockLabel);

    topLayout->addStretch();

    // =========================
    // COLOR BUTTON
    // =========================

    colorButton = new QPushButton("🎨", this);

    colorButton->setFixedSize(40, 40);

    colorButton->setStyleSheet(R"(

        QPushButton {


        }

        QPushButton:hover {
            background-color: #111111;
        }

    )");

    connect(colorButton,
            &QPushButton::clicked,
            this,
            &MainWindow::showColorPopup);

    topLayout->addWidget(colorButton);

    topLayout->addSpacing(30);

    topLayout->addWidget(dateLabel);

    // =========================
    // TIMEZONE COMBOBOX
    // =========================

    timezoneComboBox = new QComboBox(this);

    timezoneComboBox->setView(
        new QListView()
    );

    timezoneComboBox->setEditable(true);
    QListView *listView = new QListView();

    listView->setStyleSheet(QString(R"(

        QListView {

            background-color: #202020;

            color: #39FF14;

            border: 1px solid #39FF14;

            outline: 0px;

        }

        QListView::item:selected {

            background-color: #39FF14;

            color: black;

        }

    )"));

    timezoneComboBox->setView(listView);

    timezoneComboBox->completer()->setFilterMode(
        Qt::MatchContains);

    timezoneComboBox->completer()->setCompletionMode(
        QCompleter::PopupCompletion);

    timezoneComboBox->setStyleSheet(R"(

        QComboBox {
            font-size: 20px;
            color: #39FF14;
            background-color: black;
            border: 1px solid #39FF14;
            padding: 5px;
        }

        QComboBox QAbstractItemView {
            background-color: black;
            color: #39FF14;
            selection-background-color: #0f0;
            selection-color: black;
        }

    )");

    // =========================
    // LOAD TIMEZONES
    // =========================

    QList<QByteArray> zones =
        QTimeZone::availableTimeZoneIds();

    if (!zones.isEmpty())
    {
        for (const QByteArray &zoneId : zones)
        {
            timezoneComboBox->addItem(
                QString(zoneId));
        }

        QByteArray defaultZone =
            "Asia/Calcutta";

        currentZone =
            QTimeZone(defaultZone);

        int index =
            timezoneComboBox->findText(
                QString(defaultZone));

        if (index >= 0)
        {
            timezoneComboBox->setCurrentIndex(index);
        }
        else
        {
            timezoneComboBox->setCurrentIndex(0);

            currentZone =
                QTimeZone(zones.first());
        }
    }
    else
    {
        timezoneComboBox->addItem("UTC");

        currentZone =
            QTimeZone("UTC");
    }

    // =========================
    // ADD TO MAIN LAYOUT
    // =========================

    mainLayout->addLayout(topLayout);

    mainLayout->addSpacing(10);

    mainLayout->addWidget(timezoneComboBox);

    // =========================
    // WINDOW SETTINGS
    // =========================

    central->setStyleSheet(
        "background-color: black;"
    );

    setCentralWidget(central);
    setThemeColor("#39FF14");

    timer = new QTimer(this);
}


void MainWindow::applyNeonEffect(QLabel *label)
{
    QGraphicsDropShadowEffect *glow = new QGraphicsDropShadowEffect(this);
    glow->setOffset(0);
    glow->setBlurRadius(30);
    glow->setColor(QColor("#39FF14"));
    label->setGraphicsEffect(glow);
}

void MainWindow::updateClock()
{
    QDateTime now = QDateTime::currentDateTimeUtc().toTimeZone(currentZone);
    clockLabel->setText(now.toString("HH:mm:ss"));
    dateLabel->setText(now.toString("dd-MM-yyyy"));
}

void MainWindow::onTimeZoneChanged(const QString &zoneId)
{
    QTimeZone newZone(zoneId.toUtf8());
    if (newZone.isValid()) {
        currentZone = newZone;
        updateClock();
    } else {
        qDebug() << "Invalid timezone selected:" << zoneId;
    }
}

void MainWindow::showColorPopup()
{
    QMenu *menu = new QMenu(this);

    menu->setStyleSheet(R"(

        QMenu {
            background-color: black;
            border: 1px solid #808080;
            padding: 5px;
        }

    )");

    QWidget *widget = new QWidget(menu);

    QGridLayout *grid = new QGridLayout(widget);

    QStringList colors =
    {
        "#39FF14", // Green
        "#00BFFF", // Blue
        "#FFD700", // Yellow
        "#C85CFF", // Purple
        "#FF3131", // Red
        "#00FFFF"  // Cyan
    };

    int row = 0;
    int col = 0;

    for (const QString &color : colors)
    {
        QPushButton *btn = new QPushButton();

        btn->setFixedSize(20, 20);

        btn->setStyleSheet(QString(R"(

            QPushButton {
                background-color: %1;
                border-radius: 10px;
                border: 2px solid white;
            }

            QPushButton:hover {
                border: 2px solid gray;
            }

        )").arg(color));

        connect(btn,
                &QPushButton::clicked,
                this,
                [this, color, menu]()
        {
            setThemeColor(color);

            menu->close();
        });

        grid->addWidget(btn, row, col);

        col++;

        if (col > 2)
        {
            col = 0;
            row++;
        }
    }

    QWidgetAction *action =
        new QWidgetAction(menu);

    action->setDefaultWidget(widget);

    menu->addAction(action);

    // SHOW BELOW BUTTON
    menu->exec(
        colorButton->mapToGlobal(
            QPoint(0, colorButton->height())
        )
    );
}

void MainWindow::setThemeColor(
    const QString &colorCode)
{
    // CLOCK

    clockLabel->setStyleSheet(QString(
        "QLabel { "
        "font-size: 60px;"
        "color: %1;"
        "font-family: 'Courier';"
        "font-weight: bold;"
        "}"
    ).arg(colorCode));

    // DATE

    dateLabel->setStyleSheet(QString(
        "QLabel { "
        "font-size: 24px;"
        "color: %1;"
        "font-family: 'Courier';"
        "}"
    ).arg(colorCode));

    // TIMEZONE COMBO

    timezoneComboBox->setStyleSheet(QString(R"(

        QComboBox {
            font-size: 20px;
            color: %1;
            background-color: black;
            border: 1px solid %1;
            padding: 5px;
        }

        QComboBox::drop-down {
            border: none;
            width: 25px;
            background-color: black;
        }

        QComboBox::down-arrow {
            image: none;
            border-left: 5px solid transparent;
            border-right: 5px solid transparent;
            border-top: 8px solid %1;
            margin-right: 6px;
        }

        QComboBox QAbstractItemView {

            background-color: #202020;

            color: %1;

            border: 1px solid %1;

            outline: 0px;

            selection-background-color: %1;

            selection-color: black;

        }

        QListView {
            background-color: #202020;
            color: %1;
            border: 1px solid %1;
        }

    )").arg(colorCode));

    timezoneComboBox->view()->setStyleSheet(QString(R"(

        QListView {

            background-color: #202020;

            color: %1;

            border: 1px solid %1;

            outline: 0px;

        }

        QListView::item:selected {

            background-color: %1;

            color: black;

        }

    )").arg(colorCode));

    // COLOR BUTTON

    colorButton->setStyleSheet(QString(R"(

        QPushButton {
            background-color: black;
            color: %1;
            border-radius: 20px;
            font-size: 18px;
        }

    )").arg(colorCode));

    // GLOW EFFECT

    QGraphicsDropShadowEffect *clockGlow =
        new QGraphicsDropShadowEffect(this);

    clockGlow->setBlurRadius(35);

    clockGlow->setOffset(0);

    clockGlow->setColor(QColor(colorCode));

    clockLabel->setGraphicsEffect(clockGlow);

    QGraphicsDropShadowEffect *dateGlow =
        new QGraphicsDropShadowEffect(this);

    dateGlow->setBlurRadius(20);

    dateGlow->setOffset(0);

    dateGlow->setColor(QColor(colorCode));

    dateLabel->setGraphicsEffect(dateGlow);
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    hide();
    event->ignore();
}
