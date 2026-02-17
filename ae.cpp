#include <X11/Xlib.h>
#include <X11/extensions/XTest.h>
#include <unistd.h>
#include <cstdlib>
#include <ctime>
#include <iostream>

int main() {
    Display *display = XOpenDisplay(NULL);
    
    if (display == NULL) {
        std::cerr << "Cannot open display!" << std::endl;
        return 1;
    }

    std::srand(std::time(nullptr));

    KeyCode ctrl = XKeysymToKeycode(display, XStringToKeysym("Control_L"));
    KeyCode c = XKeysymToKeycode(display, XStringToKeysym("c"));

    std::cout << "Sending Ctrl+C repeatedly with random delays...\nPress Ctrl+C to stop." << std::endl;

    while (true) {
        float seconds = ((std::rand() % 9) + 2) / 10.0f;
        std::cout << "Sending Ctrl+C... " << seconds << " sec" << std::endl;

        XTestFakeKeyEvent(display, ctrl, True, 0);
        XTestFakeKeyEvent(display, c, True, 0);
        XTestFakeKeyEvent(display, c, False, 0);
        XTestFakeKeyEvent(display, ctrl, False, 0);

        XFlush(display); 

        usleep(static_cast<useconds_t>(seconds * 1000000)); 
    }

    XCloseDisplay(display);
    return 0;
}
