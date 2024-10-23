#include "mainwindow.h"
#include <QMessageBox>
#include <QDateTime>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QFileDialog>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), backupManager(new BackupManager(this)), syncManager(new SyncManager(this)), settings(new Settings("MyCompany", "FileBackupTool")), backupWidget(nullptr), syncWidget(nullptr) {
    // 创建 UI 组件
    createUI();

    // 设置窗口的初始大小
    resize(700, 650);  // 设置窗口大小为 800x600 像素

    // 备份管理连接信号和槽
    connect(backupManager, &BackupManager::progressUpdated, this, &MainWindow::updateProgress);
    connect(backupManager, &BackupManager::finished, this, [this] {
        QMessageBox::information(this, "备份完成", "备份任务已完成！");
    });

    // 同步管理器的信号和槽连接
    connect(syncManager, &SyncManager::progressUpdated, this, &MainWindow::updateProgress);
    connect(syncManager, &SyncManager::finished, this, [this] {
        QMessageBox::information(this, "同步完成", "同步任务已完成！");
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
    delete syncManager;
}

void MainWindow::createUI() {
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // 设置全局样式
    setStyleSheet(
        "QPushButton {"
        "   font-size: 20px;"  // 放大字体大小
        "   padding: 15px;"    // 增加内边距
        "   min-width: 150px;" // 最小宽度
        "   min-height: 30px;" // 最小高度
        "}"
        "QLineEdit {"
        "   font-size: 20px;"  // 放大字体大小
        "   padding: 10px;"    // 增加内边距
        "   min-height: 25px;" // 最小高度
        "}"
        "QLabel {"
        "   font-size: 23px;"  // 放大字体大小
        "}"
        "QSpinBox, QTimeEdit, QCheckBox{"
        "   font-size: 22px;"  // 放大字体大小
        "}"
        "#progressBarLabel, #syncProgressBarLabel {"
        "   font-size: 20px;"  // 标签字体大小
        "   margin-bottom: 2px;" // 标签下方的间距
        "}"
        "#myProgressBar, #mySyncProgressBar {"
        "   font-size: 20px;"  // 进度条字体大小
        "   min-height: 30px;" // 进度条最小高度
        "   border: 2px solid #0078D7;" // 自定义边框
        "   border-radius: 10px;" // 圆角
        "   background-color: #E0E0E0;" // 背景颜色
        "   text-align: center;" // 文本居中
        "}"

        );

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
    sourceDirLineEdit = new QLineEdit(this);
    QLabel *sourceLabel = new QLabel("选择要备份的源目录", this);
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
    QPushButton *syncBackButton = new QPushButton("返回", this);
    connect(syncBackButton, &QPushButton::clicked, this, [this, mainButtonWidget]() {
        syncWidget->hide();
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
    autoBackupTimeEdit = new QTimeEdit(QTime(0, 0, 5), this);
    autoBackupTimeEdit->setDisplayFormat("hh:mm:ss");

    // 进度条
    progressBar = new QProgressBar(this);
    progressBar->setObjectName("myProgressBar");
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


    // 同步界面组件
    syncWidget = new QWidget(centralWidget);
    QVBoxLayout *syncLayout = new QVBoxLayout(syncWidget);

    // 源目录选择
    QHBoxLayout *syncSourceLayout = new QHBoxLayout();
    QLabel *syncSourceLabel = new QLabel("同步目录", this);
    syncSourceDirLineEdit = new QLineEdit(this);  // 新增同步源目录编辑框
    QPushButton *syncBrowseSourceButton = new QPushButton("浏览", this);
    connect(syncBrowseSourceButton, &QPushButton::clicked, this, &MainWindow::synconBrowseSource);
    syncSourceLayout->addWidget(syncSourceLabel);
    syncSourceLayout->addWidget(syncSourceDirLineEdit);
    syncSourceLayout->addWidget(syncBrowseSourceButton);

    // 目标目录选择
    QHBoxLayout *syncTargetLayout = new QHBoxLayout();
    syncTargetDirLineEdit = new QLineEdit(this);  // 新增同步目标目录编辑框
    QLabel *syncTargetLabel = new QLabel("待同步目录", this);
    QPushButton *syncBrowseTargetButton = new QPushButton("浏览", this);
    connect(syncBrowseTargetButton, &QPushButton::clicked, this, &MainWindow::synconBrowseTarget);
    syncTargetLayout->addWidget(syncTargetLabel);
    syncTargetLayout->addWidget(syncTargetDirLineEdit);
    syncTargetLayout->addWidget(syncBrowseTargetButton);

    // 双向同步复选框
    resolveConflictsCheckBox = new QCheckBox("反向同步", this);

    // 同步按钮
    syncStartButton = new QPushButton("开始同步", this);
    connect(syncStartButton, &QPushButton::clicked, this, &MainWindow::onSyncButtonClicked);

    // 进度条
    progressBar = new QProgressBar(this);  // 新增同步进度条
    progressBar->setObjectName("mySyncProgressBar");
    progressBar->setMinimum(0);
    progressBar->setMaximum(100);

    // 添加到同步布局
    syncLayout->addLayout(syncSourceLayout);
    syncLayout->addLayout(syncTargetLayout);
    syncLayout->addWidget(resolveConflictsCheckBox);
    syncLayout->addWidget(syncStartButton);
    syncLayout->addWidget(progressBar);
    syncLayout->addWidget(syncBackButton);

    // 初始界面布局
    mainLayout->addWidget(mainButtonWidget);
    mainLayout->addWidget(backupWidget);
    mainLayout->addWidget(syncWidget);

    setCentralWidget(centralWidget);

    // 隐藏备份界面
    backupWidget->hide();
    syncWidget->hide();

    // 连接主界面按钮
    connect(mainbackupButton, &QPushButton::clicked, this, [this, mainButtonWidget]() {  // 显式捕获 backupWidget
        backupWidget->show();
        mainButtonWidget->hide();
    });
    connect(syncButton, &QPushButton::clicked, this, [this, mainButtonWidget]() {  // 显式捕获 syncWidget
        syncWidget->show();
        mainButtonWidget->hide();
    });
}

//备份源目录浏览
void MainWindow::onBrowseSource() {
    QString dir = QFileDialog::getExistingDirectory(this, tr("选择源目录"), QDir::homePath());
    if (!dir.isEmpty()) {
        sourceDirLineEdit->setText(dir);
    }
}

//备份目标目录浏览
void MainWindow::onBrowseTarget() {
    QString dir = QFileDialog::getExistingDirectory(this, tr("选择目标目录"), QDir::homePath());
    if (!dir.isEmpty()) {
        targetDirLineEdit->setText(dir);
    }
}

//同步目录浏览
void MainWindow::synconBrowseSource() {
    QString dir = QFileDialog::getExistingDirectory(this, tr("选择源目录"), QDir::homePath());
    if (!dir.isEmpty()) {
        syncSourceDirLineEdit->setText(dir);
    }
}

//待同步目录浏览
void MainWindow::synconBrowseTarget() {
    QString dir = QFileDialog::getExistingDirectory(this, tr("选择目标目录"), QDir::homePath());
    if (!dir.isEmpty()) {
        syncTargetDirLineEdit->setText(dir);
    }
}

//开始备份点击事件
void MainWindow::onBackupButtonClicked() {
    qDebug() << "onBackupButtonClicked called";

    QString sourceDir = sourceDirLineEdit->text();
    QString targetDir = targetDirLineEdit->text();
    bool incremental = incrementalCheckBox->isChecked();
    int maxThreads = maxThreadsSpinBox->value(); // 获取最大线程数

    if (sourceDir.isEmpty() || targetDir.isEmpty()) {
        QMessageBox::warning(this, "错误", "请选择源目录和目标目录。");
        return;
    }

    backupManager->setMaxThreads(maxThreads);
    backupManager->startBackup(sourceDir, targetDir, incremental);
}

//开始同步点击事件
void MainWindow::onSyncButtonClicked() {
    qDebug() << "开始同步文件";
    QString sourceDir = syncSourceDirLineEdit->text();
    QString targetDir = syncTargetDirLineEdit->text();
    bool resolveConflicts = resolveConflictsCheckBox->isChecked();

    if (sourceDir.isEmpty() || targetDir.isEmpty()) {
        QMessageBox::warning(this, "错误", "请选择要同步的目录。");
        return;
    }

    // 开始同步
    syncManager->startSync(sourceDir, targetDir, resolveConflicts);  // 第三个参数决定是否解决冲突
}

//自动备份开关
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

// 更新同步进度条
void MainWindow::updateProgress(int progress) {
    progressBar->setValue(progress);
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
        startAutoBackupTimer();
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
    if (time.isValid()) {
        QTime midnight(0, 0, 5);
        int secondsToMidnight = midnight.secsTo(time);
        autoBackupTimer->start(secondsToMidnight * 1000);  // 转换为毫秒
    }
}

void MainWindow::stopAutoBackupTimer() {
    autoBackupTimer->stop();
}
