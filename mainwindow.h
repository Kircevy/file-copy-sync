#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLineEdit>
#include <QCheckBox>
#include <QFileDialog>
#include <QVBoxLayout>
#include <QProgressBar>
#include <QTimer>
#include <QTimeEdit>  // 添加这一行
#include <QSpinBox>
#include "backupmanager.h"
#include "settings.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onBrowseSource();
    void onBrowseTarget();
    void onBackupButtonClicked();
    void onSyncButtonClicked();  // 新增的槽函数
    void onAutoBackupTimer();
    void updateProgress(int progress);
    void onAutoBackupCheckBoxToggled(bool checked);

private:
    BackupManager *backupManager;
    Settings *settings;
    QLineEdit *sourceDirLineEdit;
    QLineEdit *targetDirLineEdit;
    QCheckBox *incrementalCheckBox;
    QPushButton *browseSourceButton;
    QPushButton *browseTargetButton;
    QPushButton *backupButton;
    QPushButton *syncButton;  // 新增的按钮
    QCheckBox *autoBackupCheckBox;
    QTimeEdit *autoBackupTimeEdit;  // 使用 QTimeEdit
    QTimer *autoBackupTimer;
    QProgressBar *progressBar;
    QSpinBox *maxThreadsSpinBox;  // 添加最大线程数选择框
    QWidget *backupWidget;

    void createUI();
    void loadSettings();
    void saveSettings();
    void startAutoBackupTimer();
    void stopAutoBackupTimer();

};

#endif // MAINWINDOW_H
