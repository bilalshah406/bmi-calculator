#include "raylib.h"
#include <string>
#include <fstream>
#include <cstdio>
#include <cstdlib>

using namespace std;

// --- Global data ---
string weightText = "";
string heightText = "";
string resultText = "--";
string categoryText = "--";
string rangeText = "";

int activeBox = 0;       // 0 = none, 1 = weight, 2 = height
int categoryIndex = -1;  // -1 = no result
int currentPage = 0;     // 0 = calculator page, 1 = info page

float infoScroll = 0;     // NEW: how far the info page is scrolled down
float infoMaxScroll = 0;  // NEW: the furthest it is allowed to scroll

const char *categoryNames[4] = {
    "Underweight", "Normal", "Overweight", "Obese"
};

Color categoryColors[4] = {
    {  0, 150, 255, 255 },
    {  0, 170,  90, 255 },
    {255, 140,   0, 255 },
    {220,  50,  50, 255 }
};

const char *categoryRanges[4] = {
    "below 18.5",
    "18.5 to 24.9",
    "25.0 to 29.9",
    "30.0 and above"
};

// --- Text for the info page ---

// One explanation for each category (same order as categoryNames)
const char *categoryMeaning[4] = {
    "Your BMI is below 18.5. This means your weight is lower than what is "
    "usually healthy for your height. It can happen when the body is not "
    "getting enough food or energy. Eating regular, balanced meals can help. "
    "If you are losing weight without trying, it is a good idea to see a doctor.",

    "Your BMI is between 18.5 and 24.9. This means your weight is in the "
    "healthy range for your height. Keep doing what you are doing: eat "
    "balanced meals, stay active and get enough sleep.",

    "Your BMI is between 25.0 and 29.9. This means your weight is a little "
    "higher than the healthy range for your height. Small changes, like "
    "walking every day and having fewer sugary drinks, can slowly bring it down.",

    "Your BMI is 30.0 or more. This means your weight is well above the "
    "healthy range for your height. Over time this can raise the risk of "
    "problems like diabetes and heart disease. A doctor can help you make "
    "a safe plan to lower it step by step."
};

const int WHAT_COUNT = 2;
const char *whatIsBMI[WHAT_COUNT] = {
    "BMI stands for Body Mass Index. It is a quick way to check if your "
    "weight is healthy for your height.",

    "The formula is simple. Take your weight in kilograms and divide it by "
    "your height in meters multiplied by itself. For example, a person who "
    "weighs 70 kg and is 1.75 m tall has a BMI of 70 / (1.75 x 1.75) = 22.9."
};

const int AGE_COUNT = 4;
const char *ageInfo[AGE_COUNT] = {
    "The BMI formula does not use your age. Two people with the same weight "
    "and height always get the same number. But age changes what that "
    "number means.",

    "Adults, age 20 and above: the four groups shown above are made for you.",

    "Children and teens, age 2 to 19: they are still growing, so the adult "
    "groups do not fit them. Doctors compare their BMI with other children "
    "of the same age and sex, using special growth charts.",

    "Older adults, age 65 and above: people lose muscle as they get older, "
    "so the BMI can look normal even when body fat is high. Doctors look "
    "at other things too."
};

const int NOTE_COUNT = 2;
const char *notes[NOTE_COUNT] = {
    "BMI is only a quick check. It cannot tell the difference between "
    "muscle and fat. A very muscular person, like an athlete, can get a "
    "high BMI and still be healthy.",

    "This app is for learning only. For real health advice, please talk "
    "to a doctor."
};

// History storage (two arrays that work together)
const int MAX_HISTORY = 5;
double historyBMI[MAX_HISTORY];
int historyCat[MAX_HISTORY];
int historyCount = 0;

int getCategoryIndex(double bmi)
{
    if (bmi < 18.5) return 0;
    if (bmi < 25.0) return 1;
    if (bmi < 30.0) return 2;
    return 3;
}

bool calculateBMI(const string &weightStr, const string &heightStr,
                  double *bmiResult, int *catIndex)
{
    if (weightStr.empty() || heightStr.empty())
        return false;

    double weight = atof(weightStr.c_str());
    double heightCm = atof(heightStr.c_str());

    if (weight <= 0 || heightCm <= 0)
        return false;

    double heightM = heightCm / 100.0;
    double bmi = weight / (heightM * heightM);

    *bmiResult = bmi;
    *catIndex = getCategoryIndex(bmi);
    return true;
}

void getHealthyRange(double heightCm, double *minWeight, double *maxWeight)
{
    double heightM = heightCm / 100.0;
    *minWeight = 18.5 * heightM * heightM;
    *maxWeight = 24.9 * heightM * heightM;
}

void saveHistory()
{
    ofstream file("history.txt");

    if (!file.is_open())
        return;

    for (int i = 0; i < historyCount; i++)
    {
        file << historyBMI[i] << " " << historyCat[i] << endl;
    }

    file.close();
}

void loadHistory()
{
    ifstream file("history.txt");

    if (!file.is_open())
        return;

    double bmi;
    int cat;
    historyCount = 0;

    while (historyCount < MAX_HISTORY && file >> bmi >> cat)
    {
        if (bmi > 0 && cat >= 0 && cat <= 3)
        {
            historyBMI[historyCount] = bmi;
            historyCat[historyCount] = cat;
            historyCount++;
        }
    }

    file.close();
}

void addToHistory(double bmi, int cat)
{
    if (historyCount == MAX_HISTORY)
    {
        for (int i = 0; i < MAX_HISTORY - 1; i++)
        {
            historyBMI[i] = historyBMI[i + 1];
            historyCat[i] = historyCat[i + 1];
        }
        historyCount--;
    }

    historyBMI[historyCount] = bmi;
    historyCat[historyCount] = cat;
    historyCount++;

    saveHistory();
}

void doCalculate()
{
    double bmi;
    int cat;

    if (!calculateBMI(weightText, heightText, &bmi, &cat))
    {
        resultText = "--";
        categoryText = "Enter valid numbers";
        rangeText = "";
        categoryIndex = -1;
        return;
    }

    char buffer[64];
    snprintf(buffer, sizeof(buffer), "BMI: %.1f", bmi);
    resultText = buffer;
    categoryText = categoryNames[cat];
    categoryIndex = cat;

    double heightCm = atof(heightText.c_str());
    double minW, maxW;
    getHealthyRange(heightCm, &minW, &maxW);

    snprintf(buffer, sizeof(buffer), "Healthy: %.1f - %.1f kg", minW, maxW);
    rangeText = buffer;

    addToHistory(bmi, cat);
}

void doClear()
{
    weightText = "";
    heightText = "";
    resultText = "--";
    categoryText = "--";
    rangeText = "";
    categoryIndex = -1;
    activeBox = 1;
}

void drawInputBox(int x, int y, int w, int h,
                  const string &text, const char *hint, bool active)
{
    DrawRectangle(x, y, w, h, WHITE);

    if (active)
        DrawRectangleLinesEx(Rectangle{ (float)x, (float)y, (float)w, (float)h },
                             2.0f, BLUE);
    else
        DrawRectangleLines(x, y, w, h, DARKGRAY);

    int fontSize = 26;
    int textY = y + (h - fontSize) / 2;

    if (text.empty())
        DrawText(hint, x + 12, textY, fontSize, LIGHTGRAY);
    else
        DrawText(text.c_str(), x + 12, textY, fontSize, BLACK);
}

void drawButton(Rectangle rect, const char *label, int fontSize,
                Color normal, Color hover, Vector2 mouse)
{
    Color color = normal;
    if (CheckCollisionPointRec(mouse, rect))
        color = hover;

    DrawRectangleRec(rect, color);

    int textW = MeasureText(label, fontSize);
    DrawText(label,
             (int)rect.x + ((int)rect.width - textW) / 2,
             (int)rect.y + ((int)rect.height - fontSize) / 2,
             fontSize, WHITE);
}

// NEW: draws a long text and breaks it into lines that fit inside maxWidth.
// Returns the y position where the next text should start.
int drawParagraph(const string &text, int x, int y, int maxWidth,
                  int fontSize, Color color)
{
    string line = "";     // the line we are building
    string word = "";     // the word we are reading
    int lineHeight = fontSize + 6;

    for (int i = 0; i <= (int)text.size(); i++)
    {
        // A space (or the end of the text) means one word is finished
        if (i == (int)text.size() || text[i] == ' ')
        {
            string testLine = line;
            if (!testLine.empty())
                testLine += " ";
            testLine += word;

            // Too wide? Draw the line we have and start a new one.
            if (MeasureText(testLine.c_str(), fontSize) > maxWidth && !line.empty())
            {
                DrawText(line.c_str(), x, y, fontSize, color);
                y += lineHeight;
                line = word;
            }
            else
            {
                line = testLine;
            }

            word = "";
        }
        else
        {
            word += text[i];
        }
    }

    // Draw the last line
    if (!line.empty())
    {
        DrawText(line.c_str(), x, y, fontSize, color);
        y += lineHeight;
    }

    return y;
}

// NEW: draws a section title with a thin line under it. Returns the next y.
int drawHeading(const char *text, int x, int y, int width)
{
    DrawText(text, x, y, 20, DARKBLUE);
    DrawLine(x, y + 26, x + width, y + 26, LIGHTGRAY);
    return y + 38;
}

// CHANGED: the info page now has longer text and can scroll
void drawInfoPage(Rectangle backRect, Vector2 mouse)
{
    int W = GetScreenWidth();
    int H = GetScreenHeight();

    int x = 20;
    int textWidth = W - 40;
    int topEdge = 64;           // text is hidden above this line
    int bottomEdge = H - 95;    // text is hidden below this line

    // Start position moves up when the page is scrolled down
    int y = topEdge + 10 - (int)infoScroll;

    // --- Section 1: your result ---
    y = drawHeading("Your result", x, y, textWidth);

    if (categoryIndex >= 0)
    {
        char line[64];
        snprintf(line, sizeof(line), "%s  (%s)",
                 resultText.c_str(), categoryNames[categoryIndex]);

        DrawText(line, x, y, 20, categoryColors[categoryIndex]);
        y += 32;

        y = drawParagraph(categoryMeaning[categoryIndex], x, y, textWidth, 20, BLACK);
    }
    else
    {
        y = drawParagraph("You have not calculated anything yet. Go back, type "
                          "your weight and height, and press Calculate. Then open "
                          "this page again to read about your result.",
                          x, y, textWidth, 20, GRAY);
    }
    y += 18;

    // --- Section 2: what is BMI ---
    y = drawHeading("What is BMI?", x, y, textWidth);

    for (int i = 0; i < WHAT_COUNT; i++)
    {
        y = drawParagraph(whatIsBMI[i], x, y, textWidth, 20, BLACK);
        y += 10;
    }
    y += 8;

    // --- Section 3: the four groups ---
    y = drawHeading("The four groups", x, y, textWidth);

    y = drawParagraph("For adults, the BMI number falls into one of these four groups:",
                      x, y, textWidth, 20, BLACK);
    y += 6;

    for (int i = 0; i < 4; i++)
    {
        char line[64];
        snprintf(line, sizeof(line), "%s: %s",
                 categoryNames[i], categoryRanges[i]);

        DrawText(line, x, y, 20, categoryColors[i]);
        y += 28;
    }
    y += 12;

    // --- Section 4: age and BMI ---
    y = drawHeading("Age and BMI", x, y, textWidth);

    for (int i = 0; i < AGE_COUNT; i++)
    {
        y = drawParagraph(ageInfo[i], x, y, textWidth, 20, BLACK);
        y += 10;
    }
    y += 8;

    // --- Section 5: things to remember ---
    y = drawHeading("Good to remember", x, y, textWidth);

    for (int i = 0; i < NOTE_COUNT; i++)
    {
        y = drawParagraph(notes[i], x, y, textWidth, 20, BLACK);
        y += 10;
    }

    // How far can the page scroll? (total text height minus the visible part)
    int contentBottom = y + (int)infoScroll;
    infoMaxScroll = (float)(contentBottom - bottomEdge + 10);
    if (infoMaxScroll < 0)
        infoMaxScroll = 0;

    // Cover the top and bottom so scrolled text does not show there
    DrawRectangle(0, 0, W, topEdge, RAYWHITE);
    DrawText("About BMI", 20, 20, 28, BLACK);

    DrawRectangle(0, bottomEdge, W, H - bottomEdge, RAYWHITE);
    drawButton(backRect, "Back", 24, DARKGRAY, GRAY, mouse);

    // Small scroll bar on the right side
    if (infoMaxScroll > 0)
    {
        int trackH = bottomEdge - topEdge;
        int barH = trackH * trackH / (trackH + (int)infoMaxScroll);
        int barY = topEdge + (int)((trackH - barH) * infoScroll / infoMaxScroll);

        DrawRectangle(W - 10, barY, 5, barH, GRAY);
    }
}

void handleTyping(string *text)
{
    int key = GetCharPressed();

    while (key > 0)
    {
        char ch = (char)key;

        if ((ch >= '0' && ch <= '9') || ch == '.')
        {
            if (ch == '.' && text->find('.') != string::npos)
            {
                // ignore second dot
            }
            else if (text->size() < 8)
            {
                text->push_back(ch);
            }
        }

        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE))
    {
        if (!text->empty())
            text->pop_back();
    }
}

int main()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(420, 700, "BMI Health Calculator");
    SetWindowMinSize(420, 700);
    SetTargetFPS(60);

    loadHistory();

    while (!WindowShouldClose())
    {
        int W = GetScreenWidth();
        int H = GetScreenHeight();
        Vector2 mouse = GetMousePosition();

        Rectangle weightRect = { 20.0f, 100.0f, (float)(W - 40), 50.0f };
        Rectangle heightRect = { 20.0f, 190.0f, (float)(W - 40), 50.0f };

        int halfW = (W - 40 - 12) / 2;
        Rectangle calcRect  = { 20.0f, 260.0f, (float)halfW, 60.0f };
        Rectangle clearRect = { (float)(20 + halfW + 12), 260.0f, (float)halfW, 60.0f };

        Rectangle infoRect = { (float)(W - 80), 16.0f, 60.0f, 36.0f };
        Rectangle backRect = { 20.0f, (float)(H - 80), (float)(W - 40), 50.0f };

        // ---------- Input ----------
        if (currentPage == 0)
        {
            // Calculator page
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                if (CheckCollisionPointRec(mouse, weightRect))
                    activeBox = 1;
                else if (CheckCollisionPointRec(mouse, heightRect))
                    activeBox = 2;
                else if (CheckCollisionPointRec(mouse, calcRect))
                {
                    activeBox = 0;
                    doCalculate();
                }
                else if (CheckCollisionPointRec(mouse, clearRect))
                {
                    doClear();
                }
                else if (CheckCollisionPointRec(mouse, infoRect))
                {
                    activeBox = 0;
                    infoScroll = 0;       // NEW: always open at the top
                    currentPage = 1;
                }
                else
                    activeBox = 0;
            }

            if (activeBox == 1)
                handleTyping(&weightText);
            else if (activeBox == 2)
                handleTyping(&heightText);

            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))
                doCalculate();
        }
        else
        {
            // Info page

            // NEW: scroll with the mouse wheel or the arrow keys
            infoScroll -= GetMouseWheelMove() * 60.0f;

            if (IsKeyDown(KEY_DOWN))
                infoScroll += 8.0f;
            if (IsKeyDown(KEY_UP))
                infoScroll -= 8.0f;

            // Keep the scroll inside the allowed range
            if (infoScroll > infoMaxScroll)
                infoScroll = infoMaxScroll;
            if (infoScroll < 0)
                infoScroll = 0;

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                CheckCollisionPointRec(mouse, backRect))
            {
                currentPage = 0;
            }
        }

        // ---------- Drawing ----------
        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (currentPage == 0)
        {
            DrawText("BMI Health Calculator", 20, 20, 28, BLACK);
            drawButton(infoRect, "Info", 20, DARKBLUE, BLUE, mouse);

            DrawText("Weight (kg)", 20, 75, 20, DARKGRAY);
            drawInputBox(20, 100, W - 40, 50, weightText, "Enter weight", activeBox == 1);

            DrawText("Height (cm)", 20, 165, 20, DARKGRAY);
            drawInputBox(20, 190, W - 40, 50, heightText, "Enter height cm", activeBox == 2);

            drawButton(calcRect, "Calculate", 24, BLUE, Color{ 60, 120, 255, 255 }, mouse);
            drawButton(clearRect, "Clear", 24, DARKGRAY, GRAY, mouse);

            // History list
            DrawText("History (last 5)", 20, 340, 20, DARKGRAY);

            if (historyCount == 0)
                DrawText("No results yet", 20, 368, 18, GRAY);

            for (int i = 0; i < historyCount; i++)
            {
                char line[64];
                snprintf(line, sizeof(line), "%d.  BMI %.1f  %s",
                         i + 1, historyBMI[i], categoryNames[historyCat[i]]);

                DrawText(line, 20, 368 + i * 24, 20, categoryColors[historyCat[i]]);
            }

            // Result panel
            int panelY = H - 190;
            DrawRectangle(20, panelY, W - 40, 160, LIGHTGRAY);
            DrawRectangleLines(20, panelY, W - 40, 160, DARKGRAY);

            Color resultColor = BLACK;
            if (categoryIndex >= 0)
                resultColor = categoryColors[categoryIndex];

            DrawText(resultText.c_str(), 40, panelY + 20, 36, resultColor);
            DrawText(categoryText.c_str(), 40, panelY + 70, 24, resultColor);
            DrawText(rangeText.c_str(), 40, panelY + 115, 20, DARKGRAY);
        }
        else
        {
            drawInfoPage(backRect, mouse);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}