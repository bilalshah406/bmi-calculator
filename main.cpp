#include "raylib.h"
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <algorithm>

using namespace std;

// 1. Data and colors
string weightText, heightText, resultText = "--", categoryText = "--", rangeText;
int activeBox = 0, categoryIndex = -1, currentPage = 0;
float infoScroll = 0, maxScroll = 0;
Font font;
// These values are shared by the layout, input and drawing functions.
Vector2 mouse;
Camera2D camera;
float W, H, zoom, offset;
Rectangle weightBox, heightBox, calcButton, clearButton, infoButton, backButton;

const Color BG = {240, 244, 248, 255};
const Color INK = {26, 43, 61, 255};
const Color MUTED = {73, 91, 110, 255};
const Color BORDER = {205, 216, 226, 255};
const Color TEAL = {15, 106, 108, 255};
const Color TEAL_HOVER = {12, 83, 85, 255};
const Color NAVY = {44, 66, 88, 255};

const char *categoryNames[4] = {"Underweight", "Normal", "Overweight", "Obese"};

Color categoryColors[4] = {
    {37, 99, 155, 255}, {15, 118, 85, 255},
    {161, 93, 10, 255}, {177, 48, 62, 255}
};

const char *categoryRanges[4] = {"below 18.5", "18.5 to 24.9", "25.0 to 29.9", "30.0 and above"};

// Info page content
const char *categoryMeaning[4] = {
    "Your BMI is below 18.5. This means your weight is lower than what is usually healthy for your height. It can happen when the body is not getting enough food or energy. Eating regular, balanced meals can help. If you are losing weight without trying, it is a good idea to see a doctor.",
    "Your BMI is between 18.5 and 24.9. This means your weight is in the healthy range for your height. Keep doing what you are doing: eat balanced meals, stay active and get enough sleep.",
    "Your BMI is between 25.0 and 29.9. This means your weight is a little higher than the healthy range for your height. Small changes, like walking every day and having fewer sugary drinks, can slowly bring it down.",
    "Your BMI is 30.0 or more. This means your weight is well above the healthy range for your height. Over time this can raise the risk of problems like diabetes and heart disease. A doctor can help you make a safe plan to lower it step by step."
};

const char *whatIsBMI[] = {
    "BMI stands for Body Mass Index. It is a quick way to check if your weight is healthy for your height.",
    "The formula is simple. Take your weight in kilograms and divide it by your height in meters multiplied by itself. For example, a person who weighs 70 kg and is 1.75 m tall has a BMI of 70 / (1.75 x 1.75) = 22.9."
};

const char *ageInfo[] = {
    "The BMI formula does not use your age. Two people with the same weight and height always get the same number. But age changes what that number means.",
    "Adults, age 20 and above: the four groups shown above are made for you.",
    "Children and teens, age 2 to 19: they are still growing, so the adult groups do not fit them. Doctors compare their BMI with other children of the same age and sex, using special growth charts.",
    "Older adults, age 65 and above: people lose muscle as they get older, so the BMI can look normal even when body fat is high. Doctors look at other things too."
};

const char *notes[] = {
    "BMI is only a quick check. It cannot tell the difference between muscle and fat. A very muscular person, like an athlete, can get a high BMI and still be healthy.",
    "This app is for learning only. For real health advice, please talk to a doctor."
};

// Parallel arrays: BMI and category at the same index belong together.
const int MAX_HISTORY = 5;
double historyBMI[MAX_HISTORY];
int historyCat[MAX_HISTORY], historyCount = 0;

// 2. Calculation and file handling
int getCategoryIndex(double bmi) {
    if (bmi < 18.5) return 0;
    if (bmi < 25) return 1;
    if (bmi < 30) return 2;
    return 3;
}
bool calculateBMI(const string &weightStr, const string &heightStr, double *bmi, int *cat) {
    double weight = atof(weightStr.c_str()), height = atof(heightStr.c_str()) / 100;
    if (weight <= 0 || height <= 0) return false;
    *bmi = weight / (height * height);
    *cat = getCategoryIndex(*bmi);
    return true;
}
void getHealthyRange(double heightCm, double *minWeight, double *maxWeight) {
    double height = heightCm / 100;
    *minWeight = 18.5 * height * height;
    *maxWeight = 24.9 * height * height;
}
void saveHistory() {
    ofstream file("history.txt");
    for (int i = 0; i < historyCount; i++)
        file << historyBMI[i] << " " << historyCat[i] << '\n';
}
void loadHistory() {
    ifstream file("history.txt");
    double bmi;
    int cat;
    while (historyCount < MAX_HISTORY && file >> bmi >> cat) {
        if (bmi <= 0 || cat < 0 || cat > 3) continue;
        historyBMI[historyCount] = bmi;
        historyCat[historyCount++] = cat;
    }
}
void addToHistory(double bmi, int cat) {
    if (historyCount == MAX_HISTORY) {
        for (int i = 1; i < MAX_HISTORY; i++) {
            historyBMI[i - 1] = historyBMI[i];
            historyCat[i - 1] = historyCat[i];
        }
        historyCount--;
    }
    historyBMI[historyCount] = bmi;
    historyCat[historyCount++] = cat;
    saveHistory();
}
void doCalculate() {
    double bmi, minW, maxW;
    if (!calculateBMI(weightText, heightText, &bmi, &categoryIndex)) {
        resultText = "--";
        categoryText = "Enter valid numbers";
        rangeText.clear();
        categoryIndex = -1;
        return;
    }
    resultText = TextFormat("BMI: %.1f", bmi);
    categoryText = categoryNames[categoryIndex];
    getHealthyRange(atof(heightText.c_str()), &minW, &maxW);
    rangeText = TextFormat("Healthy: %.1f - %.1f kg", minW, maxW);
    addToHistory(bmi, categoryIndex);
}
void doClear() {
    weightText.clear();
    heightText.clear();
    rangeText.clear();
    resultText = categoryText = "--";
    categoryIndex = -1;
    activeBox = 1;
}
void handleTyping(string *text) {
    for (int key = GetCharPressed(); key > 0; key = GetCharPressed()) {
        bool digit = key >= '0' && key <= '9';
        bool dot = key == '.' && text->find('.') == string::npos;
        if ((digit || dot) && text->size() < 8) text->push_back((char)key);
    }
    if (IsKeyPressed(KEY_BACKSPACE) && !text->empty()) text->pop_back();
}

// 3. Reusable drawing functions
void label(const string &text, float x, float y, float size, Color color) {
    DrawTextEx(font, text.c_str(), {x, y}, size, 1, color);
}
float textWidth(const string &text, float size) {
    return MeasureTextEx(font, text.c_str(), size, 1).x;
}
bool hover(Rectangle box) {
    return CheckCollisionPointRec(mouse, box);
}
void button(Rectangle r, const char *text, Color color, Color over) {
    DrawRectangleRounded(r, 0.18f, 8, hover(r) ? over : color);
    label(text, r.x + (r.width - textWidth(text, 22)) / 2, r.y + (r.height - 22) / 2, 22, WHITE);
}
void inputBox(Rectangle r, const string &text, const char *hint, bool active) {
    DrawRectangleRec(r, WHITE);
    DrawRectangleLinesEx(r, active ? 2 : 1, active ? TEAL : BORDER);
    label(text.empty() ? hint : text, r.x + 12, r.y + 12, 24, text.empty() ? MUTED : INK);
}
// Word wrapping: start a new line when the next word will not fit.
float paragraph(const string &text, float y, float width, Color color = INK) {
    istringstream words(text);
    string word, line;
    while (words >> word) {
        string next = line.empty() ? word : line + " " + word;
        if (!line.empty() && textWidth(next, 18) > width) {
            label(line, 20, y, 18, color);
            y += 25;
            line = word;
        } else line = next;
    }
    label(line, 20, y, 18, color);
    return y + 34;
}
float heading(const char *text, float y, float width) {
    label(text, 20, y, 22, TEAL);
    DrawLine(20, (int)y + 29, (int)width - 20, (int)y + 29, BORDER);
    return y + 40;
}
// Draw a heading and all the paragraphs belonging to that section.
float section(const char *title, const char *lines[], int count, float y, float W) {
    y = heading(title, y + 8, W);
    for (int i = 0; i < count; i++) y = paragraph(lines[i], y, W - 45);
    return y;
}

// 4. Scrollable information page
void drawInfoPage() {
    float top = 64, bottom = H - 85, width = W - 45;
    float y = top + 10 - infoScroll;
    BeginScissorMode((int)offset, (int)(top * zoom), (int)(W * zoom), (int)((bottom - top) * zoom));
    y = heading("Your result", y, W);
    if (categoryIndex >= 0) {
        y = paragraph(resultText + " (" + categoryText + ")", y, width, categoryColors[categoryIndex]);
        y = paragraph(categoryMeaning[categoryIndex], y, width);
    } else {
        y = paragraph("You have not calculated anything yet. Go back, type your weight and height, and press Calculate. Then open this page again to read about your result.", y, width, MUTED);
    }
    y = section("What is BMI?", whatIsBMI, 2, y, W);
    y = heading("The four groups", y + 8, W);
    y = paragraph("For adults, the BMI number falls into one of these four groups:", y, width);
    for (int i = 0; i < 4; i++)
        y = paragraph(string(categoryNames[i]) + ": " + categoryRanges[i], y, width, categoryColors[i]);
    y = section("Age and BMI", ageInfo, 4, y, W);
    y = section("Good to remember", notes, 2, y, W);
    EndScissorMode();
    maxScroll = max(0.0f, y + infoScroll - bottom + 10);
    infoScroll = min(infoScroll, maxScroll);
    label("About BMI", 20, 20, 28, INK);
    button(backButton, "Back", NAVY, MUTED);
    if (maxScroll > 0) {
        float track = bottom - top, bar = track * track / (track + maxScroll);
        float barY = top + (track - bar) * infoScroll / maxScroll;
        DrawRectangle((int)W - 10, (int)barY, 5, (int)bar, MUTED);
    }
}

// 5. Window and responsive layout
void initializeProgram() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(420, 700, "BMI Health Calculator");
    SetWindowMinSize(420, 700);
    SetTargetFPS(60);
    font = GetFontDefault();
    const char *fontPath = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";
    if (FileExists(fontPath)) {
        font = LoadFontEx(fontPath, 72, nullptr, 0);
        SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
    }
    loadHistory();
}
void updateLayout() {
    zoom = min(GetScreenWidth() / 420.0f, GetScreenHeight() / 700.0f);
    W = min(GetScreenWidth() / zoom, 700.0f);
    H = GetScreenHeight() / zoom;
    offset = (GetScreenWidth() - W * zoom) / 2;
    camera = {{offset, 0}, {0, 0}, 0, zoom};
    mouse = GetScreenToWorld2D(GetMousePosition(), camera);
    float half = (W - 52) / 2;
    weightBox = {20, 100, W - 40, 50};
    heightBox = {20, 190, W - 40, 50};
    calcButton = {20, 260, half, 52};
    clearButton = {32 + half, 260, half, 52};
    infoButton = {W - 88, 16, 68, 42};
    backButton = {20, H - 65, W - 40, 48};
}

// 6. Keyboard and mouse input
void handleCalculatorInput() {
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        activeBox = 0;
        if (hover(weightBox)) activeBox = 1;
        else if (hover(heightBox)) activeBox = 2;
        else if (hover(calcButton)) doCalculate();
        else if (hover(clearButton)) doClear();
        else if (hover(infoButton)) {
            infoScroll = maxScroll = 0;
            currentPage = 1;
        }
    }
    if (activeBox == 1) handleTyping(&weightText);
    else if (activeBox == 2) handleTyping(&heightText);
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) doCalculate();
}
void handleInfoInput() {
    infoScroll -= GetMouseWheelMove() * 60;
    if (IsKeyDown(KEY_DOWN)) infoScroll += 8;
    if (IsKeyDown(KEY_UP)) infoScroll -= 8;
    infoScroll = max(0.0f, min(infoScroll, maxScroll));
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && hover(backButton)) currentPage = 0;
}
void handleInput() {
    if (currentPage == 0) handleCalculatorInput();
    else handleInfoInput();
}

// 7. Calculator drawing
void drawHistory() {
    label("History (last 5)", 20, 330, 20, INK);
    if (historyCount == 0) label("No results yet", 20, 362, 18, MUTED);
    for (int i = 0; i < historyCount; i++)
        label(TextFormat("%d.  BMI %.1f  %s", i + 1, historyBMI[i], categoryNames[historyCat[i]]),
              20, 362 + i * 25, 18, categoryColors[historyCat[i]]);
}
void drawResultPanel() {
    float y = H - 180;
    DrawRectangleRounded({20, y, W - 40, 160}, 0.12f, 8, WHITE);
    DrawRectangle(35, (int)y + 18, 4, 124, TEAL);
    Color color = categoryIndex < 0 ? INK : categoryColors[categoryIndex];
    label(resultText, 50, y + 22, 36, color);
    label(categoryText, 50, y + 71, 24, color);
    label(rangeText, 50, y + 118, 18, MUTED);
}
void drawCalculatorPage() {
    label("BMI Health Calculator", 20, 24, 23, INK);
    button(infoButton, "Info", NAVY, MUTED);
    label("Weight (kg)", 20, 75, 20, INK);
    inputBox(weightBox, weightText, "Enter weight", activeBox == 1);
    label("Height (cm)", 20, 165, 20, INK);
    inputBox(heightBox, heightText, "Enter height cm", activeBox == 2);
    button(calcButton, "Calculate", TEAL, TEAL_HOVER);
    button(clearButton, "Clear", NAVY, MUTED);
    drawHistory();
    drawResultPanel();
}
void drawScreen() {
    BeginDrawing();
    ClearBackground(BG);
    BeginMode2D(camera);
    if (currentPage == 0) drawCalculatorPage();
    else drawInfoPage();
    EndMode2D();
    EndDrawing();
}
void closeProgram() {
    if (font.texture.id != GetFontDefault().texture.id) UnloadFont(font);
    CloseWindow();
}

// 8. Main function: coordinate the different modules.
int main() {
    initializeProgram();
    while (!WindowShouldClose()) {
        updateLayout();
        handleInput();
        drawScreen();
    }
    closeProgram();
    return 0;
}
