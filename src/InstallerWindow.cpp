#include "InstallerWindow.hpp"

#include "Installer.hpp"
#include "PackageRepository.hpp"

#include <QApplication>
#include <QFont>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QPushButton>
#include <QStyle>
#include <QTextEdit>
#include <QVBoxLayout>

#include <exception>
#include <unordered_set>
#include <utility>

InstallerWindow::InstallerWindow(std::vector<Package> packages, QWidget *parent)
    : QWidget(parent),
      packages_(std::move(packages)),
      packageList_(new QListWidget(this)),
      installButton_(new QPushButton("Install selected", this)),
      logView_(new QTextEdit(this)) {
    setWindowTitle("InstallerAgent");

    auto *rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(16, 16, 16, 16);
    rootLayout->setSpacing(12);

    auto *title = new QLabel("InstallerAgent", this);
    QFont titleFont = title->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    title->setFont(titleFont);

    auto *packageLabel = new QLabel("Packages", this);

    packageList_->setSelectionMode(QAbstractItemView::NoSelection);
    packageList_->setAlternatingRowColors(true);

    for (const auto &package : packages_) {
        auto *item = new QListWidgetItem(QString::fromStdString(package.name), packageList_);
        item->setData(Qt::UserRole, QString::fromStdString(package.id));
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(Qt::Unchecked);
    }

    auto *selectAllButton = new QPushButton("Select all", this);
    selectAllButton->setIcon(style()->standardIcon(QStyle::SP_DialogApplyButton));

    auto *clearButton = new QPushButton("Clear", this);
    clearButton->setIcon(style()->standardIcon(QStyle::SP_DialogCancelButton));

    installButton_->setIcon(style()->standardIcon(QStyle::SP_ArrowForward));

    auto *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(selectAllButton);
    buttonLayout->addWidget(clearButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(installButton_);

    auto *logLabel = new QLabel("Status", this);
    logView_->setReadOnly(true);
    logView_->setMinimumHeight(140);

    rootLayout->addWidget(title);
    rootLayout->addWidget(packageLabel);
    rootLayout->addWidget(packageList_, 1);
    rootLayout->addLayout(buttonLayout);
    rootLayout->addWidget(logLabel);
    rootLayout->addWidget(logView_);

    connect(selectAllButton, &QPushButton::clicked, this, [this]() {
        setAllPackagesChecked(Qt::Checked);
    });

    connect(clearButton, &QPushButton::clicked, this, [this]() {
        setAllPackagesChecked(Qt::Unchecked);
    });

    connect(installButton_, &QPushButton::clicked, this, [this]() {
        installSelected();
    });

    loadSelectedState();
}

void InstallerWindow::loadSelectedState() {
    try {
        const auto ids = LoadSelectedPackages();
        const std::unordered_set<std::string> selected(ids.begin(), ids.end());

        for (int row = 0; row < packageList_->count(); ++row) {
            auto *item = packageList_->item(row);
            const auto id = item->data(Qt::UserRole).toString().toStdString();
            item->setCheckState(selected.contains(id) ? Qt::Checked : Qt::Unchecked);
        }
    } catch (const std::exception &error) {
        appendStatus("Failed to load selected.json: " + QString::fromLocal8Bit(error.what()));
    }
}

std::vector<std::string> InstallerWindow::selectedIds() const {
    std::vector<std::string> ids;

    for (int row = 0; row < packageList_->count(); ++row) {
        const auto *item = packageList_->item(row);

        if (item->checkState() == Qt::Checked) {
            ids.push_back(item->data(Qt::UserRole).toString().toStdString());
        }
    }

    return ids;
}

void InstallerWindow::setAllPackagesChecked(Qt::CheckState state) {
    for (int row = 0; row < packageList_->count(); ++row) {
        packageList_->item(row)->setCheckState(state);
    }
}

void InstallerWindow::installSelected() {
    const auto ids = selectedIds();

    if (ids.empty()) {
        QMessageBox::information(this, "InstallerAgent", "Select at least one package.");
        return;
    }

    installButton_->setEnabled(false);
    logView_->clear();

    try {
        SaveSelectedPackages(ids);

        for (const auto &id : ids) {
            const Package *package = FindById(packages_, id);

            if (!package) {
                appendStatus("Package not found: " + QString::fromStdString(id));
                continue;
            }

            appendStatus("Installing: " + QString::fromStdString(package->name));
            qApp->processEvents();

            if (InstallPackage(*package)) {
                appendStatus("Success: " + QString::fromStdString(package->name));
            } else {
                appendStatus("Failed: " + QString::fromStdString(package->name));
            }
        }
    } catch (const std::exception &error) {
        QMessageBox::critical(this, "InstallerAgent", error.what());
    }

    installButton_->setEnabled(true);
}

void InstallerWindow::appendStatus(const QString &message) {
    logView_->append(message);
}
