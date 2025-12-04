
#ifndef RESULTSPAGE_H
#define RESULTSPAGE_H

#include <QWidget>
#include <QPushButton>

namespace Ui {
    class ResultsPage;
}

class ResultsPage : public QWidget
{
    Q_OBJECT

signals:
    /**
     * @brief Signals that the user wants to run another vote
     */
    void voteAgain();
    /**
     * @brief Signals that the user wants to quit the application
     */
    void quit();
public slots:
    /**
     * @brief Inputs the results of the election into the UI to be displayed
     */
    void setResults(std::string results);
public:
    /**
     * @brief Create new ResultsPage object
     * @param parent parent of ResultsPage (Interface)
     */
    explicit ResultsPage(QWidget* parent = nullptr);
    /**
     * @brief Delete ResultsPage's allocated memory
     */
    ~ResultsPage();

private:
    /**
     * @brief ui set up and access to elements in ui
     */
    Ui::ResultsPage* ui;
};

#endif