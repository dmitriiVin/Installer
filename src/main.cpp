#include "InstallerWindow.hpp"
#include "PackageRepository.hpp"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QMessageBox>
#include <QString>

#include <exception>
#include <new>
#include <utility>
#include <vector>

namespace {
int ShowStartupError(const QString &stage, const std::exception &error) {
    QMessageBox::critical(nullptr, "InstallerAgent", stage + "\n\n" + QString::fromLocal8Bit(error.what()));
    return 1;
}
} // namespace

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    if (!QDir::setCurrent(QCoreApplication::applicationDirPath())) {
        QMessageBox::critical(nullptr, "InstallerAgent", "Failed to set application directory.");
        return 1;
    }

    std::vector<Package> packages;

    try {
        packages = LoadPackagesFromJson();
    } catch (const std::bad_alloc &error) {
        return ShowStartupError("Not enough memory while loading config.json.", error);
    } catch (const std::exception &error) {
        return ShowStartupError("Failed to load config.json.", error);
    }

    try {
        InstallerWindow window(std::move(packages));
        window.resize(640, 520);
        window.show();

        return app.exec();
    } catch (const std::bad_alloc &error) {
        return ShowStartupError("Not enough memory while creating the interface.", error);
    } catch (const std::exception &error) {
        return ShowStartupError("Failed to create the interface.", error);
    }
}
