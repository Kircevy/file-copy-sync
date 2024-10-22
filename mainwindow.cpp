#include "mainwindow.h"
#include <QMessageBox>
#include <QDateTime>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QFileDialog>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), backupManager(new BackupManager(this)), settings(new Settings("MyCompany", "FileBackupTool")), backupWidget(nullptr) {
    // 创建 UI 组件
    createUI();

    // 连接信号和槽
    connect(backupManager, &BackupManager::progressUpdated, this, &MainWindow::updateProgress);
    connect(backupManager, &BackupManager::finished, this, [this] {
        QMessageBox::information(this, "备份完成", "备份任务已完成！");
    });

    // 初始化定时器
    autoBackupTimer = new QTimer(this);
    connect(autoBackupTimer, &QTimer::timeout, this, &MainWindow::onAutoBackupTimer);

    // 加载设置
    loadSettings();
}

MainWindow::~MainWindow() {
    delete backupManager;
    delete settings;
}

void MainWindow::createUI() {
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // 主界面按钮布局
    QWidget *mainButtonWidget = new QWidget(centralWidget);
    QHBoxLayout *mainButtonLayout = new QHBoxLayout(mainButtonWidget);
    QPushButton *mainbackupButton = new QPushButton("备份文件", this);
    QPushButton *syncButton = new QPushButton("同步文件", this);
    mainButtonLayout->addWidget(mainbackupButton);
    mainButtonLayout->addWidget(syncButton);

    // 备份界面组件
    backupWidget = new QWidget(centralWidget);
    QVBoxLayout *backupLayout = new QVBoxLayout(backupWidget);

    // 源目录选择
    QHBoxLayout *sourceLayout = new QHBoxLayout();
    QLabel *sourceLabel = new QLabel("选择要备份的源目录", this);
    sourceDirLineEdit = new QLineEdit(this);
    browseSourceButton = new QPushButton("浏览", this);
    connect(browseSourceButton, &QPushButton::clicked, this, &MainWindow::onBrowseSource);
    sourceLayout->addWidget(sourceLabel);
    sourceLayout->addWidget(sourceDirLineEdit);
    sourceLayout->addWidget(browseSourceButton);

    // 目标目录选择
    QHBoxLayout *targetLayout = new QHBoxLayout();
    targetDirLineEdit = new QLineEdit(this);
    QLabel *targetLabel = new QLabel("选择目标目录", this);
    browseTargetButton = new QPushButton("浏览", this);
    connect(browseTargetButton, &QPushButton::clicked, this, &MainWindow::onBrowseTarget);
    targetLayout->addWidget(targetLabel);
    targetLayout->addWidget(targetDirLineEdit);
    targetLayout->addWidget(browseTargetButton);

    // 备份按钮
    backupButton = new QPushButton("开始备份", this);
    connect(backupButton, &QPushButton::clicked, this, &MainWindow::onBackupButtonClicked);

    // 返回按钮
    QPushButton *backButton = new QPushButton("返回", this);
    connect(backButton, &QPushButton::clicked, this, [this, mainButtonWidget]() {
        backupWidget->hide();
        mainButtonWidget->show();
    });

    // 增量备份复选框
    incrementalCheckBox = new QCheckBox("增量备份", this);

    // 最大线程数
    maxThreadsSpinBox = new QSpinBox(this);
    maxThreadsSpinBox->setMinimum(1);
    maxThreadsSpinBox->setMaximum(8); // 根据需要调整最大值
    maxThreadsSpinBox->setValue(4);  // 默认值为4
    QLabel *maxThreadsLabel = new QLabel("最大线程数", this);
    QHBoxLayout *maxThreadsLayout = new QHBoxLayout();
    maxThreadsLayout->addWidget(maxThreadsLabel);
    maxThreadsLayout->addWidget(maxThreadsSpinBox);

    // 自动备份复选框和时间编辑
    autoBackupCheckBox = new QCheckBox("开启自动备份", this);
    connect(autoBackupCheckBox, &QCheckBox::toggled, this, &MainWindow::onAutoBackupCheckBoxToggled);
    autoBackupTimeEdit = new QTimeEdit(QTime(0, 0, 0), this);
    autoBackupTimeEdit->setDisplayFormat("hh:mm:ss");

    // 进度条
    progressBar = new QProgressBar(this);
    progressBar->setMinimum(0);
    progressBar->setMaximum(100);

    // 添加到备份布局
    backupLayout->addLayout(sourceLayout);
    backupLayout->addLayout(targetLayout);
    backupLayout->addWidget(incrementalCheckBox);
    backupLayout->addWidget(backupButton);
    backupLayout->addLayout(maxThreadsLayout);
    backupLayout->addWidget(autoBackupCheckBox);
    backupLayout->addWidget(autoBackupTimeEdit);
    backupLayout->addWidget(progressBar);
    backupLayout->addWidget(backButton);  // 添加返回按钮

    // 初始界面布局
    mainLayout->addWidget(mainButtonWidget);
    mainLayout->addWidget(backupWidget);

    setCentralWidget(centralWidget);

    // 隐藏备份界面
    backupWidget->hide();

    // 连接主界面按钮
    connect(mainbackupButton, &QPushButton::clicked, this, [this, mainButtonWidget]() {  // 显式捕获 backupWidget
        backupWidget->show();
        mainButtonWidget->hide();
    });
    connect(syncButton, &QPushButton::clicked, this, &MainWindow::onSyncButtonClicked);
}

void MainWindow::onBrowseSource() {
    //QFileDialog::getExistingDirectory: 是一个静态方法，用于打开一个文件对话框，让用户选择一个现有的目录。
    QString dir = QFileDialog::getExistingDirectory(this, tr("选择源目录"), QDir::homePath());
    if (!dir.isEmpty()) {
        sourceDirLineEdit->setText(dir);
    }
}

void MainWindow::onBrowseTarget() {
    QString dir = QFileDialog::getExistingDirectory(this, tr("选择目标目录"), QDir::homePath());
    if (!dir.isEmpty()) {
        targetDirLineEdit->setText(dir);
    }
}

void MainWindow::onBackupButtonClicked() {
    qDebug() << "onBackupButtonClicked called";

    QString sourceDir = sourceDirLineEdit->text();
    QString targetDir = targetDirLineEdit->text();
    bool incremental = incrementalCheckBox->isChecked();
    int maxThreads = maxThreadsSpinBox->value(); //获取最大线程数

    if (sourceDir.isEmpty() || targetDir.isEmpty()) {
        QMessageBox::warning(this, "错误", "请选择源目录和目标目录。");
        return;
    }

    backupManager->setMaxThreads(maxThreads);
    backupManager->startBackup(sourceDir, targetDir, incremental);
}

void MainWindow::onSyncButtonClicked() {
    // 在这里实现同步文件的功能
    qDebug() << "同步文件功能尚未实现";
    // 你可以在这里添加代码来实现同步文件的功能
}

void MainWindow::onAutoBackupCheckBoxToggled(bool checked) {
    if (checked) {
        startAutoBackupTimer();
    } else {
        stopAutoBackupTimer();
    }
}

void MainWindow::onAutoBackupTimer() {
    if (autoBackupCheckBox->isChecked()) {
        onBackupButtonClicked();
    }
}

void MainWindow::updateProgress(int progress) {
    progressBar->setValue(progress);
}

void MainWindow::loadSettings() {
    // 从设置中加载配置
    settings->load();
    sourceDirLineEdit->setText(settings->getSourceDir());
    targetDirLineEdit->setText(settings->getTargetDir());
    autoBackupCheckBox->setChecked(settings->isAutoBackupEnabled());
    autoBackupTimeEdit->setTime(settings->getAutoBackupTime());

    if (settings->isAutoBackupEnabled()) {
        autoBackupTimer->start(settings->getAutoBackupInterval());
    }
}

void MainWindow::saveSettings() {
    // 保存当前配置到设置
    settings->setSourceDir(sourceDirLineEdit->text());
    settings->setTargetDir(targetDirLineEdit->text());
    settings->setAutoBackupEnabled(autoBackupCheckBox->isChecked());
    settings->setAutoBackupTime(autoBackupTimeEdit->time());
    settings->save();
}

void MainWindow::startAutoBackupTimer() {
    QTime time = autoBackupTimeEdit->time();
    int interval = 24 * 60 * 60 * 1000; // 默认每天一次
    if (time.isValid()) {
        QTime midnight(0, 0, 0);
        interval = midnight.secsTo(time) * 1000;
    }
    autoBackupTimer->start(interval);
}

void MainWindow::stopAutoBackupTimer() {
    autoBackupTimer->stop();
}
