
#ifndef VOTINGPAGE_H
#define VOTINGPAGE_H

#include <QWidget>
#include <QPushButton>

namespace Ui {
    class VotingPage;
}

class VotingPage : public QWidget
{
    Q_OBJECT
public:
    /**
     * @brief Create new VotingPage object
     * @param parent parent of VotingPage (Interface)
     */
    explicit VotingPage(QWidget* parent = nullptr);
    /**
     * @brief Delete VotingPage's allocated memory
     */
    ~VotingPage();

private:
    /**
     * @brief ui set up and access to elements in ui
     */
    Ui::VotingPage* ui;
};

#endif