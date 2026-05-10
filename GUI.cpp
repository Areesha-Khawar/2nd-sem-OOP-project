#include "GUI.h"

namespace Palette
{
    // Backgrounds
    const sf::Color BG{ 13,  17,  23 };   // page background
    const sf::Color SIDEBAR{ 22,  27,  34 };   // sidebar
    const sf::Color CARD{ 22,  27,  34 };   // content card
    const sf::Color CARD_ALT{ 30,  38,  48 };   // table row alt / field bg
    const sf::Color ROW_HOVER{ 37,  99, 235, 50 };

    // Borders
    const sf::Color BORDER{ 48,  54,  61 };

    // Text
    const sf::Color TEXT{ 201, 209, 217 };   // primary
    const sf::Color TEXT_DIM{ 110, 118, 129 };   // secondary / placeholder

    // Accents
    const sf::Color BLUE{ 88, 166, 255 };   // blue accent / active
    const sf::Color BLUE_BTN{ 37,  99, 235 };   // blue button
    const sf::Color BLUE_HOVER{ 29,  78, 216 };
    const sf::Color GREEN{ 63, 185,  80 };
    const sf::Color GREEN_BTN{ 22, 163,  74 };
    const sf::Color GREEN_HOVER{ 15, 130,  58 };
    const sf::Color RED{ 248,  81,  73 };
    const sf::Color RED_BTN{ 200,  50,  50 };
    const sf::Color RED_HOVER{ 160,  35,  35 };
    const sf::Color PURPLE{ 139,  92, 246 };
    const sf::Color PURPLE_BTN{ 109,  40, 217 };
    const sf::Color PURPLE_HOVER{ 91,  33, 182 };
    const sf::Color TEAL_BTN{ 20, 184, 166 };
    const sf::Color TEAL_HOVER{ 15, 150, 136 };

    // Status bar
    const sf::Color STATUS_OK{ 22,  86,  60, 230 };
    const sf::Color STATUS_ERR{ 127,  29,  29, 230 };

    // Active sidebar left bar
    const sf::Color ACTIVE_BAR{ 88, 166, 255 };
}

//constructor
GUI::GUI()
    : window(sf::VideoMode(WIN_W, WIN_H),
        "MediCore � Hospital Management System",
        sf::Style::Titlebar | sf::Style::Close),
    screen(Screen::MainMenu),
    currentUserId(-1),
    currentUserName(""),
    focusId(true),
    showPassword(false),
    loginAttempts(0),
    sidebarCount(0),
    sidebarSelected(0),
    formCount(0),
    formFocused(-1),
    formUsePanelLayout(false),
    bookStep(BookStep::Specialization),
    bookDocId(-1),
    bookDate(""),
    tableCols(0),
    tableRows(0),
    tableScroll(0),
    statusMsg("Select a role to log in."),
    statusIsError(false),
    pendingClick(false),
    sidebarItems(nullptr),
    formLabels(nullptr),
    formValues(nullptr),
    formPlaceholders(nullptr),
    formIsPassword(nullptr),
    tableHeaders(nullptr),
    tableCells(nullptr)
{
    sidebarItems = new std::string[MAX_SIDEBAR];
    formLabels = new std::string[MAX_FIELDS];
    formValues = new std::string[MAX_FIELDS];
    formPlaceholders = new std::string[MAX_FIELDS];
    formIsPassword = new bool[MAX_FIELDS]();
    tableHeaders = new std::string[MAX_COLS];
    tableCells = new std::string[MAX_ROWS * MAX_COLS];

    window.setFramerateLimit(60);
    loadFont();
    loadData();
}

//destructor
GUI::~GUI()
{
    delete[] sidebarItems;
    delete[] formLabels;
    delete[] formValues;
    delete[] formPlaceholders;
    delete[] formIsPassword;
    delete[] tableHeaders;
    delete[] tableCells;
}

//initializor
void GUI::loadFont()
{
    if (!font.loadFromFile("Font/arial.ttf"))
        setStatus("Warning: arial.ttf not found. Place it beside the .exe.", true);
}

//main running loop
void GUI::run()
{
    while (window.isOpen())
    {
        pendingClick = false;
        processEvents();
        render();
    }
}

void GUI::processEvents()
{
    sf::Event ev;
    while (window.pollEvent(ev))
    {
        if (ev.type == sf::Event::Closed)
        {
            window.close();
            return;
        }
        if (ev.type == sf::Event::MouseButtonReleased &&
            ev.mouseButton.button == sf::Mouse::Left)
        {
            pendingClick = true;
            clickPos = window.mapPixelToCoords(
                sf::Vector2i(ev.mouseButton.x, ev.mouseButton.y));
        }
        if (ev.type == sf::Event::TextEntered)
            handleTextEntered(ev.text.unicode);

        if (ev.type == sf::Event::KeyPressed)
            handleKeyPressed(ev.key.code);

        if (ev.type == sf::Event::MouseWheelScrolled &&
            screen == Screen::Dashboard)
        {
            tableScroll -= static_cast<int>(ev.mouseWheelScroll.delta);
            tableScroll = std::max(0, std::min(tableScroll, tableRows));
        }
    }

    if (pendingClick)
        handleClick(clickPos);
}

// handle Click 
void GUI::handleClick(sf::Vector2f pos)
{
    if (screen == Screen::MainMenu)
    {
        // Role buttons are drawn in renderMainMenu(); geometry here must match
        const float bx = (WIN_W - 320.f) / 2.f;
        const float bw = 320.f, bh = 50.f;
        if (sf::FloatRect(bx, 280, bw, bh).contains(pos)) goToLogin("patient");
        if (sf::FloatRect(bx, 346, bw, bh).contains(pos)) goToLogin("doctor");
        if (sf::FloatRect(bx, 412, bw, bh).contains(pos)) goToLogin("admin");
        if (sf::FloatRect(bx, 478, bw, bh).contains(pos)) window.close();
        return;
    }

    if (screen == Screen::Login)
    {
        // Field focus — geometry must match renderLogin()
        const float cw = 600.f, ch = 550.f;
        const float cx = (WIN_W - cw) / 2.f, cy = (WIN_H - ch) / 2.f - 30.f;
        const float fx = cx + 30.f;
        const float fw = cw - 60.f;

        if (sf::FloatRect(fx, cy + 148.f, fw, 40.f).contains(pos)) focusId = true;
        if (sf::FloatRect(fx, cy + 206.f, fw - 90.f, 40.f).contains(pos)) focusId = false;

        // Show / Hide password 
        if (sf::FloatRect(fx + fw - 84.f, cy + 214.f, 84.f, 26.f).contains(pos))
        {
            showPassword = !showPassword;
            return;
        }
        // Buttons
        if (sf::FloatRect(fx, cy + 296.f, fw, 46.f).contains(pos)) { attemptLogin(); return; }
        if (sf::FloatRect(fx - 20, cy + 22.f, 110.f, 38.f).contains(pos)) { goToMainMenu();  return; }
        return;

    }

    if (screen == Screen::Dashboard)
    {
        // Logout button
        const float logY = WIN_H - STATUS_H - 48.f;
        if (sf::FloatRect(12.f, logY, SIDEBAR_W - 24.f, 36.f).contains(pos))
        {
            logout();
            return;
        }

        // Sidebar items
        const float itemStartY = 90.f;
        for (int i = 0; i < sidebarCount; ++i)
        {
            sf::FloatRect r(0.f, itemStartY + i * SIDEBAR_ITEM_H,
                static_cast<float>(SIDEBAR_W), SIDEBAR_ITEM_H);
            if (r.contains(pos))
            {
                sidebarSelected = i;
                buildForm();
                tableClear();
                bookStep = BookStep::Specialization;
                bookDocId = -1;
                bookDate.clear();
                setStatus("Selected: " + sidebarItems[i]);
                if (autoExecuteOnSelect(sidebarItems[i]))
                    executeAction();
                return;
            }
        }

        // Form field focus
        formFocused = -1;
        for (int i = 0; i < formCount; ++i)
        {
            if (fieldRect(i).contains(pos))
            {
                formFocused = i;
                return;
            }
        }

        // Submit / Back 
        if (formCount > 0)
        {
            if (submitButtonRect().contains(pos))
                executeAction();
            if (formUsePanelLayout && formClearButtonRect().contains(pos))
            {
                for (int i = 0; i < formCount; ++i)
                    formValues[i].clear();
                formFocused = 0;
                setStatus("Form cleared.");
            }
        }
    }
}

//  Text / key input
void GUI::handleTextEntered(sf::Uint32 unicode)
{
    if (unicode < 32 || unicode > 126) return;
    const char c = static_cast<char>(unicode);

    if (screen == Screen::Login)
    {
        if (focusId)
        {
            if (c >= '0' && c <= '9' && idInput.size() < 8)
                idInput.push_back(c);
        }
        else
        {
            if (passwordInput.size() < 32)
                passwordInput.push_back(c);
        }
        return;
    }

    if (screen == Screen::Dashboard &&
        formFocused >= 0 && formFocused < formCount)
    {
        if (formValues[formFocused].size() < 80)
            formValues[formFocused].push_back(c);
    }
}

void GUI::handleKeyPressed(sf::Keyboard::Key key)
{
    auto backspace = [](std::string& s) { if (!s.empty()) s.pop_back(); };

    if (screen == Screen::Login)
    {
        if (key == sf::Keyboard::BackSpace)
            focusId ? backspace(idInput) : backspace(passwordInput);
        if (key == sf::Keyboard::Tab)
            focusId = !focusId;
        if (key == sf::Keyboard::Enter)
            attemptLogin();
        return;
    }

    if (screen == Screen::Dashboard)
    {
        if (formUsePanelLayout && key == sf::Keyboard::Escape && formCount > 0)
        {
            for (int i = 0; i < formCount; ++i)
                formValues[i].clear();
            formFocused = 0;
            setStatus("Form cleared.");
            return;
        }

        if (key == sf::Keyboard::BackSpace &&
            formFocused >= 0 && formFocused < formCount)
            backspace(formValues[formFocused]);

        if (key == sf::Keyboard::Tab && formCount > 0)
        {
            formFocused = (formFocused + 1) % formCount;
            return;
        }
        if (key == sf::Keyboard::Enter)
        {
            if (formFocused < formCount - 1 && formCount > 1)
                formFocused++;
            else
                executeAction();
            return;
        }
        if (key == sf::Keyboard::Up && sidebarSelected > 0)
            --sidebarSelected;
        if (key == sf::Keyboard::Down && sidebarSelected < sidebarCount - 1)
            ++sidebarSelected;
    }
}

//  Render logic
void GUI::render()
{
    window.clear(Palette::BG);

    switch (screen)
    {
    case Screen::MainMenu:  renderMainMenu();  break;
    case Screen::Login:     renderLogin();     break;
    case Screen::Dashboard: renderDashboard(); break;
    }

    renderStatusBar();
    window.display();
}

//  Main menu
void GUI::renderMainMenu()
{
    // Centred card
    const float cw = 600.f, ch = 550.f;
    const float cx = (WIN_W - cw) / 2.f, cy = (WIN_H - ch) / 2.f - 20.f;

    drawFilledRect(cx, cy, cw, ch, Palette::CARD, Palette::BORDER, 1.f);

    // Blue top strip
    drawFilledRect(cx, cy, cw, 5.f, Palette::BLUE_BTN);

    // Logo square
    drawFilledRect(cx + (cw - 52) / 2.f, cy + 78.f, 52.f, 52.f, Palette::BLUE_BTN);
    drawText("M", cx + (cw - 50) / 2.f + 14.f, cy + 88.f, 28, sf::Color::White);

    drawText("MediCore Hospital Management System", cx + 75.f, cy + 152.f, 25, Palette::BLUE);

    // Buttons
    const float bx = cx + 60.f, bw = cw - 120.f, bh = 50.f;
    const sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));

    auto btn = [&](float by, const std::string& label,
        sf::Color c, sf::Color h) {
            bool hov = sf::FloatRect(bx, by, bw, bh).contains(mouse);
            drawFilledRect(bx, by, bw, bh, hov ? h : c);
            drawText(label, bx + (bw - label.size() * 8.5f) / 2.f,
                by + 14.f, 22, sf::Color::White);
    };

    btn(280.f, "Login as Patient", Palette::BLUE_BTN, Palette::BLUE_HOVER);
    btn(346.f, "Login as Doctor", Palette::PURPLE_BTN, Palette::PURPLE_HOVER);
    btn(412.f, "Login as Admin", Palette::TEAL_BTN, Palette::TEAL_HOVER);
    btn(478.f, "Exit", Palette::RED_BTN, Palette::RED_HOVER);
}

//  Login screen
void GUI::renderLogin()
{
    const float cw = 600.f, ch = 550.f;
    const float cx = (WIN_W - cw) / 2.f, cy = (WIN_H - ch) / 2.f - 30.f;

    drawFilledRect(cx, cy, cw, ch, Palette::CARD, Palette::BORDER, 1.f);
    drawFilledRect(cx, cy, cw, 5.f, Palette::BLUE_BTN);

    // Logo
    drawFilledRect(cx + (cw - 52) / 2.f, cy + 14.f, 52.f, 52.f, Palette::BLUE_BTN);
    drawText("M", cx + (cw - 52) / 2.f + 14.f, cy + 18.f, 28, sf::Color::White);

    drawText("Welcome Back",
        cx + (cw - 160) / 2.f, cy + 80.f, 20, Palette::BLUE);
    drawText("    Sign in to your " + role + " account",
        cx + (cw - 212) / 2.f, cy + 112.f, 15, Palette::TEXT_DIM);

    const float fx = cx + 30.f, fw = cw - 60.f;

    // ID field
    drawInputBox(fx, cy + 148.f, fw, 40.f,
        "", idInput, focusId, false, "User ID");

    // Password field
    const bool maskPw = !showPassword && !passwordInput.empty();
    drawInputBox(fx, cy + 206.f, fw - 90.f, 40.f,
        "", passwordInput, !focusId, maskPw, "Password");

    // Show / Hide toggle
    const sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    bool toggleHov = sf::FloatRect(fx + fw - 84.f, cy + 214.f, 84.f, 26.f).contains(mouse);
    drawFilledRect(fx + fw - 84.f, cy + 214.f, 84.f, 26.f,
        toggleHov ? Palette::CARD_ALT : sf::Color(40, 50, 65),
        Palette::BORDER, 1.f);
    drawText(showPassword ? "Hide" : "Show",
        fx + fw - 60.f, cy + 219.f, 12, Palette::TEXT_DIM);

    // Error / hint
    if (!statusMsg.empty() && statusIsError)
        drawText(statusMsg, fx, cy + 258.f, 12, Palette::RED);

    // Attempt counter
    if (loginAttempts > 0)
    {
        std::string att = "Attempt " + std::to_string(loginAttempts) + " / 3";
        drawText(att, fx, cy + 276.f, 11,
            loginAttempts >= 2 ? Palette::RED : Palette::TEXT_DIM);
    }

    // Login button
    bool loginHov = sf::FloatRect(fx, cy + 296.f, fw, 46.f).contains(mouse);
    drawFilledRect(fx, cy + 296.f, fw, 46.f,
        loginHov ? Palette::BLUE_HOVER : Palette::BLUE_BTN);
    drawText("Sign In",
        fx + (fw - 60.f) / 2.f, cy + 310.f, 16, sf::Color::White);

    // Back button
    bool backHov = sf::FloatRect(fx, cy + 354.f, 180.f, 38.f).contains(mouse);
    drawFilledRect(fx - 20, cy + 22.f, 110.f, 38.f,
        backHov ? sf::Color(50, 55, 65) : sf::Color(38, 44, 70),
        Palette::BORDER, 1.f);
    drawText("Back to Menu", fx - 20 + 12.f, cy + 30.f, 15, sf::Color::White);
}

//  Dashboard
void GUI::renderDashboard()
{
    renderSidebar();

    // Content card
    sf::FloatRect ca = contentArea();
    drawFilledRect(ca.left, ca.top, ca.width, ca.height,
        Palette::BG, Palette::BORDER, 1.f);

    renderContentArea();
}

// Sidebar 
void GUI::renderSidebar()
{
    const float sw = static_cast<float>(SIDEBAR_W);
    const float sh = WIN_H - STATUS_H;

    drawFilledRect(0, 0, sw, sh, Palette::SIDEBAR);
    drawFilledRect(sw - 1.f, 0, 1.f, sh, Palette::BORDER);   // right border

    // Role badge
    std::string badge = (role == "patient") ? "Patient": (role == "doctor") ? "Doctor" : "Admin";
    drawFilledRect(10.f, 10.f, sw - 20.f, 28.f, Palette::BLUE_BTN);
    drawText(badge, 10.f + (sw - 20.f - badge.size() * 8.f) / 2.f, 15.f, 18, sf::Color::White);

    // User info lines
    drawText(currentUserName, 12.f, 45.f, 17, Palette::TEXT);

    if (role == "patient")
    {
        Patient* p = patients.findById(currentUserId);
        if (p)
        {
            drawText(pkr(p->getBalance()), 12.f, 63.f, 15, Palette::BLUE);
        }
    }
    else if (role == "doctor")
    {
        Doctor* d = doctors.findById(currentUserId);
        if (d) drawText(d->getSpecialization(), 12.f, 63.f, 15, Palette::BLUE);
    }

    // Divider
    drawFilledRect(10.f, 86.f, sw - 20.f, 1.f, Palette::BORDER);

    // Menu items
    for (int i = 0; i < sidebarCount; ++i)
        drawSidebarItem(90.f + i * SIDEBAR_ITEM_H, sidebarItems[i],
            i == sidebarSelected);

    // Logout button
    const float logY = WIN_H - STATUS_H - 48.f;
    const sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    bool logHov = sf::FloatRect(12.f, logY, sw - 24.f, 36.f).contains(mouse);
    drawFilledRect(12.f, logY, sw - 24.f, 36.f,
        logHov ? Palette::RED_HOVER : Palette::RED_BTN);
    drawText("Logout",
        3.f + (sw - 24.f - 52.f) / 2.f, logY + 5.f,
        20, sf::Color::White);
}

// Content area 
void GUI::renderContentArea()
{
    sf::FloatRect ca = contentArea();

    // Page title from selected sidebar item
    std::string title = (sidebarCount > 0)
        ? sidebarItems[sidebarSelected] : "Dashboard";
    drawText(title, ca.left + 20.f, ca.top + 16.f, 20, Palette::BLUE);
    drawFilledRect(ca.left + 16.f, ca.top + 44.f,
        ca.width - 32.f, 1.f, Palette::BORDER);

    // Show table if populated
    if (tableRows > 0 || tableCols > 0)
        renderTable(tableRect());

    // Show form fields
    if (formCount > 0)
        renderForm(formRect());

    // Empty state
    if (tableRows == 0 && formCount == 0)
    {
        drawText("Select an option from the sidebar.",
            ca.left + 20.f, ca.top + 64.f, 18, Palette::TEXT_DIM);
    }
}

//  Table
void GUI::renderTable(sf::FloatRect area)
{
    if (tableCols <= 0) return;

    const float rowH = 30.f;
    const float colW = (area.width - 16.f) / tableCols;
    const float headerY = area.top;
    const float dataY = area.top + rowH;

    drawFilledRect(area.left, headerY, area.width, rowH, Palette::CARD_ALT);

    float xPos = area.left + 8.f; 

    for (int c = 0; c < tableCols; ++c)
    {
        drawText(tableHeaders[c],xPos, headerY + 8.f,15, Palette::BLUE);
        float currentWidth;

        if (c < tableCols - 2)
            currentWidth = colW * (3.0f / 4.0f) ;
        else
            currentWidth = colW * (1.25f) + 80;

        xPos += currentWidth;
    }

    drawFilledRect(area.left, headerY + rowH, area.width, 1.f, Palette::BORDER);

    const int maxVisible = static_cast<int>((area.height - rowH) / rowH);
    const int start = std::max(0, std::min(tableScroll, tableRows));
    const int end = std::min(start + maxVisible, tableRows);

    for (int r = start; r < end; ++r)
    {
        float ry = dataY + (r - start) * rowH;

        sf::Color rowBg = (r % 2 == 0) ? Palette::BG : Palette::CARD_ALT;
        drawFilledRect(area.left, ry, area.width, rowH, rowBg);
        drawFilledRect(area.left, ry + rowH - 1.f, area.width, 1.f, Palette::BORDER);

        float xPos = area.left + 8.f; // Reset xPos for the start of this row

        for (int c = 0; c < tableCols; ++c)
        {
            drawText(tableCells[tableCellIndex(r, c)],
                xPos, ry + 8.f,
                15, Palette::TEXT);

            float currentWidth;
            if (c < tableCols - 2)
                currentWidth = colW * (3.0f / 4.0f);
            else
                currentWidth = colW * (1.25f)+ 80;

            xPos += currentWidth;
        }
    }

    if (tableRows > maxVisible) // Scroll hint
    {
        std::string hint = "Rows " + std::to_string(start + 1) + " - " +
            std::to_string(end) + " of " +
            std::to_string(tableRows) +
            "   (scroll: mouse wheel)";

        drawText(hint, area.left + 750.f,
            area.top + area.height + 380, 18, Palette::TEXT_DIM);
    }
}

//Form 
void GUI::renderForm(sf::FloatRect area)
{
    (void)area;
    for (int i = 0; i < formCount; ++i)
    {
        sf::FloatRect fr = fieldRect(i);
        drawInputBox(fr.left, fr.top, fr.width, fr.height,
            formLabels[i], formValues[i],
            formFocused == i, formIsPassword[i],
            formPlaceholders[i]);
    }

    const sf::FloatRect sbr = submitButtonRect();
    const sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    bool hovSubmit = sbr.contains(mouse);
    drawFilledRect(sbr.left, sbr.top, sbr.width, sbr.height,
        hovSubmit ? Palette::BLUE_HOVER : Palette::BLUE_BTN);
    drawText("Submit", sbr.left + (sbr.width - 56.f) / 2.f, sbr.top + 12.f, 16, sf::Color::White);

    if (formUsePanelLayout)
    {
        const sf::FloatRect cbr = formClearButtonRect();
        bool hovClear = cbr.contains(mouse);
        drawFilledRect(cbr.left, cbr.top, cbr.width, cbr.height,
            hovClear ? sf::Color(50, 55, 65) : sf::Color(60, 60, 70),
            Palette::BORDER, 1.f);
        drawText("Back", cbr.left + 28.f, cbr.top + 12.f, 15, sf::Color::White);
    }
}

void GUI::renderStatusBar() // status show below
{
    const float y = WIN_H - STATUS_H;
    drawFilledRect(0, y, WIN_W, STATUS_H,
        statusIsError ? Palette::STATUS_ERR : Palette::STATUS_OK);
    drawText(statusMsg, 14.f, y + 9.f, 18, sf::Color::White);
}

void GUI::drawFilledRect(float x, float y, float w, float h,
    sf::Color fill, sf::Color outline, float ot)
{
    sf::RectangleShape r(sf::Vector2f(w, h));
    r.setPosition(x, y);
    r.setFillColor(fill);
    if (ot > 0.f)
    {
        r.setOutlineColor(outline);
        r.setOutlineThickness(ot);
    }
    window.draw(r);
}

void GUI::drawText(const std::string& str, float x, float y, unsigned int size, sf::Color color)
{
    sf::Text t(str, font, size);
    t.setPosition(x, y);
    t.setFillColor(color);
    window.draw(t);
}

bool GUI::drawButton(float x, float y, float w, float h, const std::string& label,
    sf::Color color, sf::Color hoverColor)
{
    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    bool hov = sf::FloatRect(x, y, w, h).contains(mouse);
    drawFilledRect(x, y, w, h, hov ? hoverColor : color);
    drawText(label, x + (w - label.size() * 8.f) / 2.f,
        y + (h - 16.f) / 2.f, 15, sf::Color::White);
    return hov && pendingClick;
}

void GUI::drawInputBox(float x, float y, float w, float h, const std::string& label,
    const std::string& value, bool focused, bool masked, const std::string& placeholder)
{
    if (!label.empty())
        drawText(label, x, y - 23.f, 16, Palette::TEXT_DIM);

    sf::Color border = focused ? Palette::BLUE : Palette::BORDER;
    drawFilledRect(x, y, w, h, Palette::CARD_ALT, border, focused ? 1.5f : 1.f);

    const std::string ph = placeholder.empty() ? std::string("(type here)") : placeholder;
    std::string display;
    sf::Color textCol;
    if (value.empty())
    {
        display = ph;
        textCol = Palette::TEXT_DIM;
    }
    else
    {
        display = masked ? std::string(value.size(), '*') : value;
        textCol = Palette::TEXT;
    }

    drawText(display, x + 10.f, y + (h - 16.f) / 2.f, 14, textCol);

    if (focused && isCursorOn())
    {
        float advance = 0.f;
        if (!value.empty())
        {
            if (masked)
            {
                sf::Text tmp(std::string(value.size(), '*'), font, 14);
                advance = tmp.getLocalBounds().width + 1.f;
            }
            else
            {
                sf::Text tmp(value, font, 14);
                advance = tmp.getLocalBounds().width + 1.f;
            }
        }
        drawFilledRect(x + 10.f + advance, y + 8.f, 2.f, h - 16.f, Palette::BLUE);
    }
}

void GUI::drawSidebarItem(float y, const std::string& label, bool active)
{
    const float sw = static_cast<float>(SIDEBAR_W);
    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    bool hov = sf::FloatRect(0.f, y, sw, SIDEBAR_ITEM_H).contains(mouse);

    // Background
    if (active)
        drawFilledRect(0.f, y, sw, SIDEBAR_ITEM_H,
            sf::Color(37, 99, 235, 50));
    else if (hov)
        drawFilledRect(0.f, y, sw, SIDEBAR_ITEM_H,
            sf::Color(255, 255, 255, 10));

    // Active left bar
    if (active)
        drawFilledRect(0.f, y, 3.f, SIDEBAR_ITEM_H, Palette::BLUE);

    sf::Color tc = (active || hov) ? Palette::TEXT : Palette::TEXT_DIM;
    drawText(label, 14.f, y + 10.f, 17, tc);
}

//layout geometry calculation
sf::FloatRect GUI::contentArea() const
{
    return sf::FloatRect(
        static_cast<float>(SIDEBAR_W), 0.f,
        static_cast<float>(WIN_W - SIDEBAR_W),
        static_cast<float>(WIN_H - STATUS_H));
}

sf::FloatRect GUI::tableRect() const
{
    sf::FloatRect ca = contentArea();
    // If form is also showing, table gets top ~220px; otherwise full height
    float h = (formCount > 0) ? 210.f : ca.height - 60.f;
    return sf::FloatRect(ca.left + 16.f, ca.top + 54.f,
        ca.width - 32.f, h);
}

sf::FloatRect GUI::formRect() const
{
    sf::FloatRect ca = contentArea();
    float topOffset = (tableRows > 0) ? 280.f : 60.f;
    return sf::FloatRect(ca.left + 20.f, ca.top + topOffset,
        ca.width - 40.f, ca.height - topOffset - 10.f);
}

float GUI::panelFormAnchorY() const
{
    sf::FloatRect ca = contentArea();
    // Title ~16px, separator at +44; leave space so labels (drawn 18px above boxes) never clash
    const float headerBottom = ca.top + 44.f;
    const float gapAfterRule = 52.f;
    float anchor = headerBottom + gapAfterRule;

    if (tableRows > 0 || tableCols > 0)
    {
        sf::FloatRect tr = tableRect();
        anchor = std::max(anchor, tr.top + tr.height + 20.f);
    }
    return anchor;
}

sf::FloatRect GUI::fieldRect(int index) const
{
    // Graphics::showFormPanel layout: contentX+28, vertical anchor below header/table, gap 68
    if (formUsePanelLayout && formCount > 0)
    {
        sf::FloatRect ca = contentArea();
        const float formX = ca.left + 28.f;
        const float formY = panelFormAnchorY();
        const bool twoCol = (formCount > 4);
        const float cw = ca.width;
        const float fieldW = twoCol ? (cw - 80.f) / 2.f : (cw - 80.f);
        const float fieldH = 40.f;
        const float gapY = 68.f;
        const int col = twoCol ? (index % 2) : 0;
        const int row = twoCol ? (index / 2) : index;
        return sf::FloatRect(
            formX + col * (fieldW + 20.f),
            formY + 30.f + row * gapY,
            fieldW, fieldH);
    }

    sf::FloatRect fr = formRect();
    if (formCount > 4)
    {
        int   col = index % 2;
        int   row = index / 2;
        float fw = (fr.width - 16.f) / 2.f;
        return sf::FloatRect(fr.left + col * (fw + 16.f),
            fr.top + 22.f + row * 72.f,
            fw, 40.f);
    }
    return sf::FloatRect(fr.left, fr.top + 22.f + index * 72.f,
        fr.width, 40.f);
}

sf::FloatRect GUI::submitButtonRect() const
{
    if (formUsePanelLayout && formCount > 0)
    {
        sf::FloatRect ca = contentArea();
        const float formX = ca.left + 28.f;
        const float formY = panelFormAnchorY();
        const bool twoCol = (formCount > 4);
        const float gapY = 68.f;
        const int rows = twoCol ? (formCount + 1) / 2 : formCount;
        const float btnY = formY + 30.f + rows * gapY + 12.f;
        return sf::FloatRect(formX, btnY, 220.f, 42.f);
    }
    sf::FloatRect fr = formRect();
    const float btnY = fr.top + formCount * 72.f + 10.f;
    return sf::FloatRect(fr.left, btnY, 180.f, 42.f);
}

sf::FloatRect GUI::formClearButtonRect() const
{
    sf::FloatRect s = submitButtonRect();
    return sf::FloatRect(s.left + 230.f, s.top, 100.f, 42.f);
}

void GUI::setStatus(const std::string& msg, bool isError)
{
    statusMsg = msg;
    statusIsError = isError;
}

bool GUI::isCursorOn() const
{
    float t = cursorClock.getElapsedTime().asSeconds();
    return (static_cast<int>(t * 2) % 2 == 0);
}

