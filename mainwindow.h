#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QComboBox>
#include <QTimer>
#include <QTimeZone>
#include <QGraphicsDropShadowEffect>
#include <QSystemTrayIcon>
#include <QCloseEvent>
#include <QPushButton>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void updateClock();
    void onTimeZoneChanged(const QString &zoneId);

    void showColorPopup();
    void setThemeColor(const QString &colorCode);

private:
    QLabel *clockLabel;
    QLabel *dateLabel;

    QComboBox *timezoneComboBox;

    QPushButton *colorButton;

    QTimer *timer;

    QTimeZone currentZone;

    QSystemTrayIcon *trayIcon;

    void setupUI();

    void applyNeonEffect(QLabel *label);
};

#endif // MAINWINDOW_H
