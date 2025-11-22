#include <QtTest/QtTest>
#include <QSignalSpy>
#include <QPushButton>
#include <QTextBrowser>
#include "../src/HelpPage.h"

class HelpPageTest : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();
    
    /**
     * @brief Tests that the text is what it is supposed to be
     */
    void testHelpTextContent();
    /**
     * @brief Tests that the return button emits the signal correctly
     */
    void testReturnButtonEmitsSignal();

private:
    HelpPage *helpPage;
};

void HelpPageTest::init()
{
    helpPage = new HelpPage();
    helpPage->show();
    QTest::qWaitForWindowExposed(helpPage);
}

void HelpPageTest::cleanup()
{
    delete helpPage;
    helpPage = nullptr;
}


void HelpPageTest::testHelpTextContent()
{
    QTextBrowser *helpText = helpPage->findChild<QTextBrowser*>("helpText");
    QVERIFY(helpText != nullptr);
    
    QString actualText = helpText->toPlainText();
    
    QString expectedText = "";
        
    QVERIFY(!actualText.isEmpty());
    
    QCOMPARE(actualText, expectedText);
    
    qDebug() << "Help text content is correct";
    qDebug() << "Help text:" << actualText;
}


void HelpPageTest::testReturnButtonEmitsSignal()
{
    QSignalSpy spy(helpPage, &HelpPage::returnToPage);
    
    QPushButton *returnButton = helpPage->findChild<QPushButton*>("returnButton");
    QVERIFY(returnButton != nullptr);
    
    QTest::mouseClick(returnButton, Qt::LeftButton);
    
    QCOMPARE(spy.count(), 1);
    
    qDebug() << "Return button emits returnToPage signal";
}

QTEST_MAIN(HelpPageTest)
#include "HelpPageTest.moc"