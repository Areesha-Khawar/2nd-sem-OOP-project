#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Storage.h"
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"

class GUI
{
public:
    GUI();
    ~GUI();

    GUI(const GUI&) = delete;
    GUI& operator=(const GUI&) = delete;
    GUI(GUI&&) = delete;
    GUI& operator=(GUI&&) = delete;

    void run();

private:
    // Constants 
    static constexpr int   WIN_W = 1280;
    static constexpr int   WIN_H = 720;
    static constexpr int   SIDEBAR_W = 200;
    static constexpr int   STATUS_H = 36;
    static constexpr float SIDEBAR_ITEM_H = 38.f;
    static constexpr int   MAX_SIDEBAR = 12;
    static constexpr int   MAX_FIELDS = 8;
    static constexpr int   MAX_COLS = 8;
    static constexpr int   MAX_ROWS = 100;

    // Screen state 
    enum class Screen { MainMenu, Login, Dashboard };

    // SFML objects 
    sf::RenderWindow window;
    sf::Font         font;
    sf::Clock        cursorClock;

    //  Data stores 
    Storage<Patient>      patients;
    Storage<Doctor>       doctors;
    Storage<Admin>        admins;
    Storage<Appointment>  appointments;
    Storage<Bill>         bills;
    Storage<Prescription> prescriptions;

    // Application state 
    Screen      screen;
    std::string role;           // "patient" | "doctor" | "admin"
    int         currentUserId;
    std::string currentUserName;

    // Login state
    std::string idInput;
    std::string passwordInput;
    bool        focusId;
    bool        showPassword;
    int         loginAttempts;

    // Sidebar / form / table buffers 
    std::string* sidebarItems;
    std::string* formLabels;
    std::string* formValues;

    /// Placeholder text inside fields (Graphics-style form panel)
    std::string* formPlaceholders;
    bool* formIsPassword;
    bool         formUsePanelLayout;

    std::string* tableHeaders;
    std::string* tableCells;

    int sidebarCount;
    int sidebarSelected;

    int formCount;
    int formFocused;

    int tableCols;
    int tableRows;
    int tableScroll;

    enum class BookStep { Specialization, DoctorId, Date, TimeSlot };
    BookStep    bookStep;
    int         bookDocId;     
    std::string bookDate;      

    // Status bar 
    std::string statusMsg;
    bool    statusIsError;

    // Mouse click tracking
    bool pendingClick;
    sf::Vector2f clickPos;

    void loadData();
    void loadFont();

    void processEvents();
    void handleClick(sf::Vector2f pos);
    void handleTextEntered(sf::Uint32 unicode);
    void handleKeyPressed(sf::Keyboard::Key key);
    void render();

    void renderMainMenu();
    void renderLogin();
    void renderDashboard();
    void renderStatusBar();
    void renderSidebar();
    void renderContentArea();
    void renderTable(sf::FloatRect area);
    void renderForm(sf::FloatRect area);

    void drawFilledRect(float x, float y, float w, float h,
        sf::Color fill,
        sf::Color outline = sf::Color::Transparent,
        float outlineThick = 0.f);

    void drawText(const std::string& str, float x, float y,
        unsigned int size, sf::Color color);

    bool drawButton(float x, float y, float w, float h,
        const std::string& label,
        sf::Color color, sf::Color hoverColor);

    void drawInputBox(float x, float y, float w, float h,
        const std::string& label,
        const std::string& value,
        bool focused, bool masked,
        const std::string& placeholder = "");

    void drawSidebarItem(float y, const std::string& label, bool active);

    sf::FloatRect contentArea() const;   
    sf::FloatRect tableRect()   const;   
    sf::FloatRect formRect()    const;   
    sf::FloatRect fieldRect(int index) const;
    sf::FloatRect submitButtonRect() const;
    sf::FloatRect formClearButtonRect() const;
    
    float         panelFormAnchorY() const;
    void          validateAddDoctorFields();
    void          validateBookAppointmentFields();

    void goToMainMenu();
    void goToLogin(const std::string& selectedRole);
    void attemptLogin();
    void goToDashboard();
    void logout();

    void buildSidebar();
    void buildForm();
    bool autoExecuteOnSelect(const std::string& action) const;

    void executeAction();
    void executePatientAction(const std::string& action);
    void executeDoctorAction(const std::string& action);
    void executeAdminAction(const std::string& action);

    void tableClear();
    void tableSetHeaders(const std::string* headers, int count);
    void tableAddRow(const std::string* row, int count);
    void tablePopulateDoctors();
    void tablePopulatePatients();
    void tablePopulateAppointmentsForPatient();
    void tablePopulatePrescriptionsForPatient();
    void tablePopulateBillsForPatient(bool unpaidOnly);

    void        setStatus(const std::string& msg, bool isError = false);
    bool        isCursorOn() const;
    static std::string todayDate();
    static int  nextId(int currentMax) { return currentMax + 1; }
    static std::string pkr(float v);

    static bool parseInt(const std::string& s, int& out);
    static bool parseFloat(const std::string& s, float& out);

    int tableCellIndex(int row, int col) const { return row * MAX_COLS + col; }
};