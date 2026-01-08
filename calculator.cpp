#include <FL/Fl.H>
#include <FL/Fl_Window.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Input.H>
#include <cstdlib>
#include <string>

Fl_Input *display;
double first = 0;
char op = 0;

void button_cb(Fl_Widget *w, void *) {
    std::string label = ((Fl_Button*)w)->label();

    if (isdigit(label[0])) {
        display->value((std::string(display->value()) + label).c_str());
    }
    else if (label == "C") {
        display->value("");
        first = 0;
        op = 0;
    }
    else if (label == "=") {
        double second = atof(display->value());
        double result = 0;

        if (op == '+') result = first + second;
        else if (op == '-') result = first - second;
        else if (op == '*') result = first * second;
        else if (op == '/') result = (second != 0) ? first / second : 0;

        display->value(std::to_string(result).c_str());
    }
    else {
        first = atof(display->value());
        op = label[0];
        display->value("");
    }
}

int main() {
    Fl_Window window(300, 350, "Simple GUI Calculator");

    display = new Fl_Input(20, 20, 260, 40);
    display->readonly(1);

    const char *buttons[4][4] = {
        {"7","8","9","/"},
        {"4","5","6","*"},
        {"1","2","3","-"},
        {"0","C","=","+"}
    };

    int x = 20, y = 80;
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            Fl_Button *b = new Fl_Button(x, y, 60, 40, buttons[r][c]);
            b->callback(button_cb);
            x += 65;
        }
        x = 20;
        y += 45;
    }

    window.end();
    window.show();
    return Fl::run();
}
