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
#include <QTimeEdit>
#include <QSpinBox>
#include "backupmanager.h"
#include "syncmanager.h"
#include "settings.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onBrowseSource();   // 源目录浏览
    void onBrowseTarget();   // 目标目录浏览
    void onBackupButtonClicked(); // 同步按钮点击槽函数
    void onSyncButtonClicked();  // 同步按钮点击槽函数
    void onAutoBackupTimer();
    void updateProgress(int progress);
    void onAutoBackupCheckBoxToggled(bool checked);
    void synconBrowseSource();  // 同步源目录浏览
    void synconBrowseTarget();  // 同步目标目录浏览
    //void onSyncStartButtonClicked();  // 开始同步

private:
    BackupManager *backupManager;
    SyncManager *syncManager;  // 新增同步管理器
    Settings *settings;
    QLineEdit *sourceDirLineEdit;
    QLineEdit *targetDirLineEdit;
    QCheckBox *incrementalCheckBox;
    QCheckBox *resolveConflictsCheckBox;
    QPushButton *browseSourceButton;
    QPushButton *browseTargetButton;
    QPushButton *backupButton;
    QPushButton *syncStartButton;
    QPushButton *syncButton;
    QCheckBox *autoBackupCheckBox;
    QTimeEdit *autoBackupTimeEdit;
    QTimer *autoBackupTimer;
    QProgressBar *progressBar;
    QSpinBox *maxThreadsSpinBox;  // 最大线程数选择框
    QWidget *backupWidget;
    QWidget *syncWidget;
    QLineEdit *syncSourceDirLineEdit;  // 新增同步源目录编辑框
    QLineEdit *syncTargetDirLineEdit;  // 新增同步目标目录编辑框
    // QPushButton *syncStartButton;      // 新增同步开始按钮
    // QProgressBar *syncProgressBar;     // 新增同步进度条

    void createUI();
    void loadSettings();
    void saveSettings();
    void startAutoBackupTimer();
    void stopAutoBackupTimer();

};

#endif // MAINWINDOW_H
