
#ifndef HELPPAGE_H
#define HELPPAGE_H

#include <QWidget>
#include <QPushButton>

namespace Ui {
    class HelpPage;
}

class HelpPage : public QWidget
{
    Q_OBJECT

signals:
    /**
     * @brief Send signal to interface to indicate returning to previous page
     */
    void returnToPage();
public:
    /**
     * @brief Create new HelpPage object
     * @param parent parent of HelpPage (Interface)
     */
    explicit HelpPage(QWidget* parent = nullptr);
    /**
     * @brief Delete HelpPage's allocated memory
     */
    ~HelpPage();

private:
    /**
     * @brief ui set up and access to elements in ui
     */
    Ui::HelpPage* ui;
};

#endif