
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QStringListModel>
#include <QPushButton>
#include <QMessageBox>
#include <QFile>
#include <QDir>

namespace Ui {
    class MainWindow;
}

class MainWindow : public QWidget
{
    Q_OBJECT

signals:
    /**
     * @brief Indicates that user requested election result calculation to begin
     * @param ballotFiles Indicates the ballot files in this election (which has election type and seats in it)
     * @param shuffleEnable Indicates if shuffle is enabled, if the election is a test or not
     */
    void beginVotingSignal(std::vector<std::string> ballotFiles, bool shuffleEnabled);
private slots:
    /**
     * @brief how the user adds a ballot to the list
     */
    void addBallot();
    /**
     * @brief how the user removes a selected ballot from the list
     */
    void removeBallot();
    /**
     * @brief how the user starts the election
     */
    void beginVoting();
public:
    /**
     * @brief Create new HelpPage object
     * @param parent parent of HelpPage (Interface)
     */
    explicit MainWindow(QWidget* parent = nullptr);
    /**
     * @brief Delete MainWindow's allocated memory
     */
    ~MainWindow();

private:
    /**
     * @brief ui set up and access to elements in ui
     */
    Ui::MainWindow* ui;
    /**
     * @brief How the ballot files gets stored in the UI before being used in the election
     */
    QStringListModel *model;
};

#endif