# Buglist - Project 2
## Bug 1
There is currently an occasional bug when running SystemTest, MainWindowTest, or InterfaceTest. Be sure to repeat the process until getting the correct result (passing all the test without an error) until the bug is handled.

    ./HelpPageTest
    ./InterfaceTest
    ./MainWindowTest
    ./ResultsPageTest
    ./SystemTest
    ./test or ./ctest

## Bug 2
### If build might fail depending on the environment with the output:

    'Test run of "moc" executable "$HOME/repo-Team5/Lib/qt_linux/qt_install/libexec/moc" failed.' or something similar:
### To fix the bug, run: 

    chmod +x $HOME/repo-Team5/Lib/qt_linux/qt_install/libexec/*
Verify with (should show that it is executable): 

    ls -l $HOME/repo-Team5/Lib/qt_linux/qt_install/libexec/moc
