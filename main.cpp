#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include "Calculator.h"

std::string formatDouble(double value) {
    std::ostringstream oss;
    oss << std::setprecision(12) << value;
    std::string str = oss.str();

    size_t dot = str.find('.');
    if (dot != std::string::npos) {
        size_t lastNonZero = str.find_last_not_of('0');
        if (lastNonZero > dot) {
            str.erase(lastNonZero + 1);
        }
        if (str.back() == '.') str.pop_back();
    }
    return str;
}

class Button {
public:
    Button(sf::Vector2f position, sf::Vector2f size, const std::string &text, sf::Font &font)
            : rect(size), label(text, font, 28) {
        rect.setPosition(position);
        rect.setFillColor(sf::Color(70, 70, 150));
        rect.setOutlineThickness(2);
        rect.setOutlineColor(sf::Color::Black);

        label.setFillColor(sf::Color::White);
        sf::FloatRect bounds = label.getLocalBounds();
        label.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
        label.setPosition(position.x + size.x / 2.0f, position.y + size.y / 2.0f);
    }

    void draw(sf::RenderWindow &window) const {
        window.draw(rect);
        window.draw(label);
    }

    bool isMouseOver(sf::Vector2i mousePos) const {
        return rect.getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePos));
    }

    std::string getText() const {
        return label.getString();
    }

private:
    sf::RectangleShape rect;
    sf::Text label;
};

struct CalculatorState {
    std::string currentInput;
    double firstNumber = 0;
    char currentOp = 0;
    bool waitingForSecond = false;
    bool errorFlag = false;
};

std::vector<Button> createButtons(sf::Font &font, float startX, float startY, float btnW, float btnH, float spacing) {
    std::vector<std::string> buttonLabels = {
            "7", "8", "9", "/",
            "4", "5", "6", "*",
            "1", "2", "3", "-",
            "0", ".", "C", "+"
    };
    std::vector<Button> buttons;
    for (size_t i = 0; i < buttonLabels.size(); ++i) {
        int row = static_cast<int>(i) / 4;
        int col = static_cast<int>(i) % 4;
        buttons.emplace_back(
                sf::Vector2f(startX + col * (btnW + spacing), startY + row * (btnH + spacing)),
                sf::Vector2f(btnW, btnH),
                buttonLabels[i],
                font
        );
    }
    return buttons;
}

Button createEqualButton(sf::Font &font, float startX, float startY, float btnW, float btnH, float spacing) {
    return Button(sf::Vector2f(startX + 3 * (btnW + spacing), startY + 4 * (btnH + spacing) - 10),
                  sf::Vector2f(btnW, btnH), "=", font);
}

void handleDigitOrDot(const std::string &label, CalculatorState &state, sf::Text &displayText) {
    if (state.errorFlag) {
        state.currentInput.clear();
        state.errorFlag = false;
        state.waitingForSecond = false;
        state.currentOp = 0;
        state.firstNumber = 0;
        displayText.setString("0");
    }
    if (label == "." && state.currentInput.find('.') != std::string::npos)
        return;

    state.currentInput += label;
    displayText.setString(state.currentInput);
}

void handleOperation(const std::string &label, CalculatorState &state, sf::Text &displayText) {
    if (state.errorFlag) {
        state.errorFlag = false;
        state.currentInput.clear();
        state.waitingForSecond = false;
        state.currentOp = 0;
        state.firstNumber = 0;
        displayText.setString("0");
    }

    if (!state.waitingForSecond && !state.currentInput.empty()) {
        state.firstNumber = std::stod(state.currentInput);
        state.currentOp = label[0];
        state.waitingForSecond = true;
        state.currentInput.clear();
        displayText.setString("");
    } else if (state.waitingForSecond && state.currentInput.empty()) {
        state.currentOp = label[0];
    }
}

void handleClear(CalculatorState &state, sf::Text &displayText) {
    state.currentInput.clear();
    displayText.setString("0");
    state.waitingForSecond = false;
    state.currentOp = 0;
    state.firstNumber = 0;
    state.errorFlag = false;
}

void handleEquals(Calculator &calc, const Button &equalBtn, sf::Vector2i mousePos,
                  CalculatorState &state, sf::Text &displayText) {
    if (!equalBtn.isMouseOver(mousePos)) return;

    if (!state.errorFlag && state.waitingForSecond && !state.currentInput.empty()) {
        double secondNumber = std::stod(state.currentInput);
        calc.setNumber1(state.firstNumber);
        calc.setNumber2(secondNumber);
        calc.setOperation(state.currentOp);

        try {
            double result = calc.compute();
            std::string resultStr = formatDouble(result);
            displayText.setString(resultStr);
            state.currentInput = resultStr;
            state.firstNumber = result;
            state.waitingForSecond = false;
            state.currentOp = 0;
            state.errorFlag = false;
        } catch (const std::exception &) {
            displayText.setString("Error");
            state.errorFlag = true;
            state.waitingForSecond = false;
            state.currentOp = 0;
            state.currentInput.clear();
        }
    } else if (state.errorFlag) {
        displayText.setString("0");
        state.errorFlag = false;
        state.currentInput.clear();
        state.waitingForSecond = false;
        state.currentOp = 0;
        state.firstNumber = 0;
    }
}

void processAllButtons(const std::vector<Button> &buttons, sf::Vector2i mousePos,
                       CalculatorState &state, sf::Text &displayText) {
    for (const auto &btn : buttons) {
        if (!btn.isMouseOver(mousePos)) continue;

        std::string label = btn.getText();
        if (label == "0" || label == "1" || label == "2" || label == "3" ||
            label == "4" || label == "5" || label == "6" || label == "7" ||
            label == "8" || label == "9" || label == ".") {
            handleDigitOrDot(label, state, displayText);
        } else if (label == "+" || label == "-" || label == "*" || label == "/") {
            handleOperation(label, state, displayText);
        } else if (label == "C") {
            handleClear(state, displayText);
        }
    }
}

void render(sf::RenderWindow &window, const sf::RectangleShape &displayBg,
            const sf::Text &displayText, const std::vector<Button> &buttons,
            const Button &equalBtn) {
    window.clear(sf::Color(220, 220, 250));
    window.draw(displayBg);
    window.draw(displayText);
    for (const auto &btn : buttons) btn.draw(window);
    equalBtn.draw(window);
    window.display();
}


int main() {
    sf::RenderWindow window(sf::VideoMode(400, 550), "Calculator");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.loadFromFile("assets/fonts/ofont.ru_Gravity.ttf")) {

    }

    sf::Text displayText("0", font, 40);
    displayText.setFillColor(sf::Color::Black);
    displayText.setPosition(20, 30);
    sf::RectangleShape displayBg(sf::Vector2f(360, 70));
    displayBg.setFillColor(sf::Color::White);
    displayBg.setOutlineThickness(2);
    displayBg.setOutlineColor(sf::Color::Black);
    displayBg.setPosition(20, 20);


    float startX = 30, startY = 130, btnW = 70, btnH = 60, spacing = 15;
    auto buttons = createButtons(font, startX, startY, btnW, btnH, spacing);
    auto equalBtn = createEqualButton(font, startX, startY, btnW, btnH, spacing);

    Calculator calc;
    CalculatorState state;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();

            if (event.type == sf::Event::MouseButtonPressed) {
                sf::Vector2i mousePos = sf::Mouse::getPosition(window);
                processAllButtons(buttons, mousePos, state, displayText);
                handleEquals(calc, equalBtn, mousePos, state, displayText);
            }
        }
        render(window, displayBg, displayText, buttons, equalBtn);
    }


    return 0;
}