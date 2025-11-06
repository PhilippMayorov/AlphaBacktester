#include "MainWindow.h"
#include <QApplication>

/**
 * @brief Entry point for the backtesting application.
 * 
 * Initializes the Qt application and displays the main window.
 */
int main(int argc, char *argv[])
{
    // Initialize Qt application
    QApplication app(argc, argv);
    
    // Create and display the main window
    MainWindow window;
    window.show();
    
     // Start the main event loopgi
    return app.exec();
}
