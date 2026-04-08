#include <SFML/Graphics.hpp>
#include <string>
#include "WalletSystem.h"
#include <optional>
#include <variant>

using namespace std;

enum class AppState { LOGIN, REGISTER, DASHBOARD };

class Button {
public:
    sf::RectangleShape shape;
    sf::Text label;
    bool hovered = false;

    Button(const std::string& text, sf::Font& font, float x, float y, float w, float h)
        : label(font)
    {
        shape.setPosition(sf::Vector2f(x, y));
        shape.setSize(sf::Vector2f(w, h));
        shape.setFillColor(sf::Color(240, 240, 255));
        shape.setOutlineColor(sf::Color(100, 100, 200));
        shape.setOutlineThickness(2);

        label.setString(text);
        label.setCharacterSize(22);
        label.setPosition(sf::Vector2f(x + w / 4, y + h / 4));
        label.setFillColor(sf::Color(30, 30, 60));
    }

    void update(const sf::Vector2f& mousePos) {
        hovered = shape.getGlobalBounds().contains(mousePos);
        if (hovered) {
            shape.setFillColor(sf::Color(180, 200, 255));
            shape.setOutlineColor(sf::Color(30, 90, 200));
        }
        else {
            shape.setFillColor(sf::Color(240, 240, 255));
            shape.setOutlineColor(sf::Color(100, 100, 200));
        }
    }

    bool isClicked(const sf::Vector2f& mousePos) const {
        return shape.getGlobalBounds().contains(mousePos);
    }

    void draw(sf::RenderWindow& window) const {
        window.draw(shape);
        window.draw(label);
    }
};

int main() {
    sf::RenderWindow window(sf::VideoMode(sf::Vector2u(820, 780)), "Digital Wallet");
    sf::Font font;
    if (!font.openFromFile("arial.ttf") && !font.openFromFile("C:/Windows/Fonts/arial.ttf"))
        return 1;

    WalletSystem wallet;
    const std::string dataFile = "wallet_data.dat";
    wallet.setAutoSaveFile(dataFile);
    if (!wallet.loadFromFile(dataFile)) {
        // Starting with fresh data
    }

    // --- Login/Register UI ---
    sf::Text title(font);
    title.setString("Digital Wallet Login");
    title.setCharacterSize(40);
    title.setStyle(sf::Text::Bold);
    title.setPosition(sf::Vector2f(200, 60));
    title.setFillColor(sf::Color(30, 90, 200));

    sf::Text usernameLabel(font);
    usernameLabel.setString("Username:");
    usernameLabel.setCharacterSize(24);
    usernameLabel.setPosition(sf::Vector2f(150, 150));
    usernameLabel.setFillColor(sf::Color::Black);

    sf::Text passwordLabel(font);
    passwordLabel.setString("Password:");
    passwordLabel.setCharacterSize(24);
    passwordLabel.setPosition(sf::Vector2f(150, 220));
    passwordLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape usernameBox(sf::Vector2f(300, 40));
    usernameBox.setPosition(sf::Vector2f(300, 145));
    usernameBox.setFillColor(sf::Color(230, 230, 230));
    usernameBox.setOutlineColor(sf::Color::Black);
    usernameBox.setOutlineThickness(2);

    sf::RectangleShape passwordBox(sf::Vector2f(300, 40));
    passwordBox.setPosition(sf::Vector2f(300, 215));
    passwordBox.setFillColor(sf::Color(230, 230, 230));
    passwordBox.setOutlineColor(sf::Color::Black);
    passwordBox.setOutlineThickness(2);

    sf::Text usernameText(font);
    usernameText.setString("");
    usernameText.setCharacterSize(24);
    usernameText.setPosition(sf::Vector2f(310, 150));
    usernameText.setFillColor(sf::Color::Black);

    sf::Text passwordText(font);
    passwordText.setString("");
    passwordText.setCharacterSize(24);
    passwordText.setPosition(sf::Vector2f(310, 220));
    passwordText.setFillColor(sf::Color::Black);

    Button loginBtn("Login", font, 300, 280, 120, 40);
    Button registerBtn("Register", font, 480, 280, 120, 40);

    sf::Text statusText(font);
    statusText.setString("");
    statusText.setCharacterSize(20);
    statusText.setPosition(sf::Vector2f(200, 340));
    statusText.setFillColor(sf::Color::Red);

    string usernameInput, passwordInput;
    bool typingUsername = true;

    // --- Dashboard UI ---
    sf::Text dashboardTitle(font);
    dashboardTitle.setString("Welcome to Your Wallet!");
    dashboardTitle.setCharacterSize(32);
    dashboardTitle.setPosition(sf::Vector2f(180, 40));
    dashboardTitle.setFillColor(sf::Color::Black);

    sf::Text balanceText(font);
    balanceText.setString("Balance: $0.00");
    balanceText.setCharacterSize(28);
    balanceText.setPosition(sf::Vector2f(250, 120));
    balanceText.setFillColor(sf::Color::Blue);

    Button sendMoneyBtn("Send Money", font, 100, 200, 200, 40);
    Button viewHistoryBtn("Transaction History", font, 100, 260, 200, 40);
    Button logoutBtn("Logout", font, 320, 400, 160, 50);

    // Send Money UI
    sf::Text sendMoneyTitle(font);
    sendMoneyTitle.setString("Send Money");
    sendMoneyTitle.setCharacterSize(28);
    sendMoneyTitle.setPosition(sf::Vector2f(250, 40));
    sendMoneyTitle.setFillColor(sf::Color::Black);

    sf::Text recipientLabel(font);
    recipientLabel.setString("Recipient:");
    recipientLabel.setCharacterSize(22);
    recipientLabel.setPosition(sf::Vector2f(100, 120));
    recipientLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape recipientBox(sf::Vector2f(300, 40));
    recipientBox.setPosition(sf::Vector2f(220, 115));
    recipientBox.setFillColor(sf::Color(230, 230, 230));
    recipientBox.setOutlineColor(sf::Color::Black);
    recipientBox.setOutlineThickness(2);

    sf::Text recipientText(font);
    recipientText.setString("");
    recipientText.setCharacterSize(22);
    recipientText.setPosition(sf::Vector2f(230, 120));
    recipientText.setFillColor(sf::Color::Black);

    sf::Text amountLabel(font);
    amountLabel.setString("Amount:");
    amountLabel.setCharacterSize(22);
    amountLabel.setPosition(sf::Vector2f(100, 180));
    amountLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape amountBox(sf::Vector2f(300, 40));
    amountBox.setPosition(sf::Vector2f(220, 175));
    amountBox.setFillColor(sf::Color(230, 230, 230));
    amountBox.setOutlineColor(sf::Color::Black);
    amountBox.setOutlineThickness(2);

    sf::Text amountText(font);
    amountText.setString("");
    amountText.setCharacterSize(22);
    amountText.setPosition(sf::Vector2f(230, 180));
    amountText.setFillColor(sf::Color::Black);

    Button sendBtn("Send", font, 220, 240, 120, 40);
    Button sendBackBtn("Back", font, 360, 240, 120, 40);

    // Transaction History UI
    sf::Text historyTitle(font);
    historyTitle.setString("Transaction History");
    historyTitle.setCharacterSize(28);
    historyTitle.setPosition(sf::Vector2f(200, 40));
    historyTitle.setFillColor(sf::Color::Black);

    vector<sf::Text> historyEntries;
    Button historyBackBtn("Back", font, 320, 500, 160, 40);

    // Add more buttons for features
    Button requestMoneyBtn("Request Money", font, 100, 320, 200, 40);
    Button pendingRequestsBtn("Pending Requests", font, 100, 380, 200, 40);
    Button changePasswordBtn("Change Password", font, 100, 440, 200, 40);
    Button notificationsBtn("Notifications", font, 100, 500, 200, 40);
    Button topRecipientsBtn("Top Recipients", font, 100, 560, 200, 40);
    // Admin buttons (positions will be adjusted as needed)
    Button listUsersBtn("List Users", font, 600, 60, 200, 40);
    Button suspendUserBtn("Suspend User", font, 600, 110, 200, 40);
    Button activateUserBtn("Activate User", font, 600, 160, 200, 40);
    Button adjustBalanceBtn("Adjust Balance", font, 600, 210, 200, 40);
    Button deleteUserBtn("Delete User", font, 600, 260, 200, 40);
    Button addUserBtn("Add User", font, 600, 310, 200, 40);
    Button editUserBtn("Edit User", font, 600, 360, 200, 40);
    Button viewUserTransBtn("User Transactions", font, 600, 410, 200, 40);

    // Add Friends & Blocking buttons
    Button addFriendBtn("Add Friend", font, 100, 620, 200, 40);
    Button removeFriendBtn("Remove Friend", font, 100, 680, 200, 40);
    Button viewFriendsBtn("View Friends", font, 100, 740, 200, 40);
    Button blockUserBtn("Block User", font, 350, 620, 200, 40);
    Button unblockUserBtn("Unblock User", font, 350, 680, 200, 40);
    Button checkBlockedBtn("Check Blocked", font, 350, 740, 200, 40);

    // Admin: View User Transactions, All Users with Balances, User Locked, System Bank Balance
   // Button viewUserTransBtn("User Transactions", font, 600, 200, 200, 40);
    Button allUsersBalancesBtn("All Users' Balances", font, 600, 260, 200, 40);
    Button checkLockedBtn("Check User Locked", font, 600, 320, 200, 40);
    Button sysBankBalanceBtn("System Bank Balance", font, 600, 380, 200, 40);

    // State for dashboard menu
    enum class DashboardScreen { MAIN, SEND_MONEY, VIEW_HISTORY, REQUEST_MONEY, PENDING_REQUESTS, CHANGE_PASSWORD, NOTIFICATIONS, TOP_RECIPIENTS, LIST_USERS, SUSPEND_USER, ACTIVATE_USER, ADJUST_BALANCE, DELETE_USER, UNLOCK_USER, ADD_FRIEND, REMOVE_FRIEND, VIEW_FRIENDS, BLOCK_USER, UNBLOCK_USER, CHECK_BLOCKED, VIEW_USER_TRANS, ALL_USERS_BALANCES, CHECK_LOCKED, SYS_BANK_BALANCE, ADD_USER, EDIT_USER };
    DashboardScreen dashboardScreen = DashboardScreen::MAIN;

    string recipientInput, amountInput;
    bool typingRecipient = false, typingAmount = false;
    string sendMoneyStatus;

    // Request Money UI
    sf::Text requestMoneyTitle(font);
    requestMoneyTitle.setString("Request Money");
    requestMoneyTitle.setCharacterSize(28);
    requestMoneyTitle.setPosition(sf::Vector2f(250, 40));
    requestMoneyTitle.setFillColor(sf::Color::Black);

    sf::Text senderLabel(font);
    senderLabel.setString("Sender:");
    senderLabel.setCharacterSize(22);
    senderLabel.setPosition(sf::Vector2f(100, 120));
    senderLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape senderBox(sf::Vector2f(300, 40));
    senderBox.setPosition(sf::Vector2f(220, 115));
    senderBox.setFillColor(sf::Color(230, 230, 230));
    senderBox.setOutlineColor(sf::Color::Black);
    senderBox.setOutlineThickness(2);

    sf::Text senderText(font);
    senderText.setString("");
    senderText.setCharacterSize(22);
    senderText.setPosition(sf::Vector2f(230, 120));
    senderText.setFillColor(sf::Color::Black);

    sf::Text reqAmountLabel(font);
    reqAmountLabel.setString("Amount:");
    reqAmountLabel.setCharacterSize(22);
    reqAmountLabel.setPosition(sf::Vector2f(100, 180));
    reqAmountLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape reqAmountBox(sf::Vector2f(300, 40));
    reqAmountBox.setPosition(sf::Vector2f(220, 175));
    reqAmountBox.setFillColor(sf::Color(230, 230, 230));
    reqAmountBox.setOutlineColor(sf::Color::Black);
    reqAmountBox.setOutlineThickness(2);

    sf::Text reqAmountText(font);
    reqAmountText.setString("");
    reqAmountText.setCharacterSize(22);
    reqAmountText.setPosition(sf::Vector2f(230, 180));
    reqAmountText.setFillColor(sf::Color::Black);

    sf::Text reqDescLabel(font);
    reqDescLabel.setString("Description:");
    reqDescLabel.setCharacterSize(22);
    reqDescLabel.setPosition(sf::Vector2f(100, 240));
    reqDescLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape reqDescBox(sf::Vector2f(300, 40));
    reqDescBox.setPosition(sf::Vector2f(220, 235));
    reqDescBox.setFillColor(sf::Color(230, 230, 230));
    reqDescBox.setOutlineColor(sf::Color::Black);
    reqDescBox.setOutlineThickness(2);

    sf::Text reqDescText(font);
    reqDescText.setString("");
    reqDescText.setCharacterSize(22);
    reqDescText.setPosition(sf::Vector2f(230, 240));
    reqDescText.setFillColor(sf::Color::Black);

    Button reqSendBtn("Request", font, 220, 300, 120, 40);
    Button reqBackBtn("Back", font, 360, 300, 120, 40);

    string senderInput, reqAmountInput, reqDescInput, requestMoneyStatus;
    bool typingSender = false, typingReqAmount = false, typingReqDesc = false;

    // Pending Requests UI
    sf::Text pendingTitle(font);
    pendingTitle.setString("Pending Requests");
    pendingTitle.setCharacterSize(28);
    pendingTitle.setPosition(sf::Vector2f(200, 40));
    pendingTitle.setFillColor(sf::Color::Black);

    vector<sf::Text> pendingEntries;
    vector<Button> approveBtns;
    vector<Button> rejectBtns;
    Button pendingBackBtn("Back", font, 320, 500, 160, 40);
    string pendingStatus;

    // Change Password UI
    sf::Text changePassTitle(font);
    changePassTitle.setString("Change Password");
    changePassTitle.setCharacterSize(28);
    changePassTitle.setPosition(sf::Vector2f(200, 40));
    changePassTitle.setFillColor(sf::Color::Black);

    sf::Text oldPassLabel(font), newPassLabel(font);
    oldPassLabel.setString("Old Password:");
    oldPassLabel.setCharacterSize(22);
    oldPassLabel.setPosition(sf::Vector2f(100, 120));
    oldPassLabel.setFillColor(sf::Color::Black);
    newPassLabel.setString("New Password:");
    newPassLabel.setCharacterSize(22);
    newPassLabel.setPosition(sf::Vector2f(100, 180));
    newPassLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape oldPassBox(sf::Vector2f(300, 40));
    oldPassBox.setPosition(sf::Vector2f(250, 115));
    oldPassBox.setFillColor(sf::Color(230, 230, 230));
    oldPassBox.setOutlineColor(sf::Color::Black);
    oldPassBox.setOutlineThickness(2);
    sf::RectangleShape newPassBox(sf::Vector2f(300, 40));
    newPassBox.setPosition(sf::Vector2f(250, 175));
    newPassBox.setFillColor(sf::Color(230, 230, 230));
    newPassBox.setOutlineColor(sf::Color::Black);
    newPassBox.setOutlineThickness(2);

    sf::Text oldPassText(font), newPassText(font);
    oldPassText.setString("");
    oldPassText.setCharacterSize(22);
    oldPassText.setPosition(sf::Vector2f(260, 120));
    oldPassText.setFillColor(sf::Color::Black);
    newPassText.setString("");
    newPassText.setCharacterSize(22);
    newPassText.setPosition(sf::Vector2f(260, 180));
    newPassText.setFillColor(sf::Color::Black);

    Button changePassBtn("Change", font, 250, 240, 120, 40);
    Button changePassBackBtn("Back", font, 390, 240, 120, 40);
    string oldPassInput, newPassInput, changePassStatus;
    bool typingOldPass = false, typingNewPass = false;

    // Notifications UI
    sf::Text notifTitle(font);
    notifTitle.setString("Notifications");
    notifTitle.setCharacterSize(28);
    notifTitle.setPosition(sf::Vector2f(250, 40));
    notifTitle.setFillColor(sf::Color::Black);
    vector<sf::Text> notifEntries;
    Button notifBackBtn("Back", font, 320, 500, 160, 40);

    // Top Recipients UI
    sf::Text topRecTitle(font);
    topRecTitle.setString("Top Recipients");
    topRecTitle.setCharacterSize(28);
    topRecTitle.setPosition(sf::Vector2f(250, 40));
    topRecTitle.setFillColor(sf::Color::Black);
    vector<sf::Text> topRecEntries;
    Button topRecBackBtn("Back", font, 320, 500, 160, 40);

    // Add Friend UI
    sf::Text addFriendTitle(font);
    addFriendTitle.setString("Add Friend");
    addFriendTitle.setCharacterSize(28);
    addFriendTitle.setPosition(sf::Vector2f(250, 40));
    addFriendTitle.setFillColor(sf::Color::Black);

    sf::Text addFriendLabel(font);
    addFriendLabel.setString("Friend Username:");
    addFriendLabel.setCharacterSize(22);
    addFriendLabel.setPosition(sf::Vector2f(100, 120));
    addFriendLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape addFriendBox(sf::Vector2f(300, 40));
    addFriendBox.setPosition(sf::Vector2f(300, 115));
    addFriendBox.setFillColor(sf::Color(230, 230, 230));
    addFriendBox.setOutlineColor(sf::Color::Black);
    addFriendBox.setOutlineThickness(2);

    sf::Text addFriendText(font);
    addFriendText.setString("");
    addFriendText.setCharacterSize(22);
    addFriendText.setPosition(sf::Vector2f(310, 120));
    addFriendText.setFillColor(sf::Color::Black);

    Button addFriendActionBtn("Add", font, 300, 180, 120, 40);
    Button addFriendBackBtn("Back", font, 440, 180, 120, 40);
    string addFriendInput, addFriendStatus;
    bool typingAddFriend = false;

    // Remove Friend UI
    sf::Text removeFriendTitle(font);
    removeFriendTitle.setString("Remove Friend");
    removeFriendTitle.setCharacterSize(28);
    removeFriendTitle.setPosition(sf::Vector2f(250, 40));
    removeFriendTitle.setFillColor(sf::Color::Black);

    sf::Text removeFriendLabel(font);
    removeFriendLabel.setString("Friend Username:");
    removeFriendLabel.setCharacterSize(22);
    removeFriendLabel.setPosition(sf::Vector2f(100, 120));
    removeFriendLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape removeFriendBox(sf::Vector2f(300, 40));
    removeFriendBox.setPosition(sf::Vector2f(300, 115));
    removeFriendBox.setFillColor(sf::Color(230, 230, 230));
    removeFriendBox.setOutlineColor(sf::Color::Black);
    removeFriendBox.setOutlineThickness(2);

    sf::Text removeFriendText(font);
    removeFriendText.setString("");
    removeFriendText.setCharacterSize(22);
    removeFriendText.setPosition(sf::Vector2f(310, 120));
    removeFriendText.setFillColor(sf::Color::Black);

    Button removeFriendActionBtn("Remove", font, 300, 180, 120, 40);
    Button removeFriendBackBtn("Back", font, 440, 180, 120, 40);
    string removeFriendInput, removeFriendStatus;
    bool typingRemoveFriend = false;

    // View Friends UI
    sf::Text viewFriendsTitle(font);
    viewFriendsTitle.setString("Friends List");
    viewFriendsTitle.setCharacterSize(28);
    viewFriendsTitle.setPosition(sf::Vector2f(250, 40));
    viewFriendsTitle.setFillColor(sf::Color::Black);
    vector<sf::Text> friendsEntries;
    Button viewFriendsBackBtn("Back", font, 320, 500, 160, 40);

    // Block User UI
    sf::Text blockUserTitle(font);
    blockUserTitle.setString("Block User");
    blockUserTitle.setCharacterSize(28);
    blockUserTitle.setPosition(sf::Vector2f(250, 40));
    blockUserTitle.setFillColor(sf::Color::Black);

    sf::Text blockUserLabel(font);
    blockUserLabel.setString("Username:");
    blockUserLabel.setCharacterSize(22);
    blockUserLabel.setPosition(sf::Vector2f(100, 120));
    blockUserLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape blockUserBox(sf::Vector2f(300, 40));
    blockUserBox.setPosition(sf::Vector2f(300, 115));
    blockUserBox.setFillColor(sf::Color(230, 230, 230));
    blockUserBox.setOutlineColor(sf::Color::Black);
    blockUserBox.setOutlineThickness(2);

    sf::Text blockUserText(font);
    blockUserText.setString("");
    blockUserText.setCharacterSize(22);
    blockUserText.setPosition(sf::Vector2f(310, 120));
    blockUserText.setFillColor(sf::Color::Black);

    Button blockUserActionBtn("Block", font, 300, 180, 120, 40);
    Button blockUserBackBtn("Back", font, 440, 180, 120, 40);
    string blockUserInput, blockUserStatus;
    bool typingBlockUser = false;

    // Unblock User UI
    sf::Text unblockUserTitle(font);
    unblockUserTitle.setString("Unblock User");
    unblockUserTitle.setCharacterSize(28);
    unblockUserTitle.setPosition(sf::Vector2f(250, 40));
    unblockUserTitle.setFillColor(sf::Color::Black);

    sf::Text unblockUserLabel(font);
    unblockUserLabel.setString("Username:");
    unblockUserLabel.setCharacterSize(22);
    unblockUserLabel.setPosition(sf::Vector2f(100, 120));
    unblockUserLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape unblockUserBox(sf::Vector2f(300, 40));
    unblockUserBox.setPosition(sf::Vector2f(300, 115));
    unblockUserBox.setFillColor(sf::Color(230, 230, 230));
    unblockUserBox.setOutlineColor(sf::Color::Black);
    unblockUserBox.setOutlineThickness(2);

    sf::Text unblockUserText(font);
    unblockUserText.setString("");
    unblockUserText.setCharacterSize(22);
    unblockUserText.setPosition(sf::Vector2f(310, 120));
    unblockUserText.setFillColor(sf::Color::Black);

    Button unblockUserActionBtn("Unblock", font, 300, 180, 120, 40);
    Button unblockUserBackBtn("Back", font, 440, 180, 120, 40);
    string unblockUserInput, unblockUserStatus;
    bool typingUnblockUser = false;

    // Check Blocked UI
    sf::Text checkBlockedTitle(font);
    checkBlockedTitle.setString("Check Blocked");
    checkBlockedTitle.setCharacterSize(28);
    checkBlockedTitle.setPosition(sf::Vector2f(250, 40));
    checkBlockedTitle.setFillColor(sf::Color::Black);

    sf::Text checkBlockedLabel(font);
    checkBlockedLabel.setString("Username:");
    checkBlockedLabel.setCharacterSize(22);
    checkBlockedLabel.setPosition(sf::Vector2f(100, 120));
    checkBlockedLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape checkBlockedBox(sf::Vector2f(300, 40));
    checkBlockedBox.setPosition(sf::Vector2f(300, 115));
    checkBlockedBox.setFillColor(sf::Color(230, 230, 230));
    checkBlockedBox.setOutlineColor(sf::Color::Black);
    checkBlockedBox.setOutlineThickness(2);

    sf::Text checkBlockedText(font);
    checkBlockedText.setString("");
    checkBlockedText.setCharacterSize(22);
    checkBlockedText.setPosition(sf::Vector2f(310, 120));
    checkBlockedText.setFillColor(sf::Color::Black);

    Button checkBlockedActionBtn("Check", font, 300, 180, 120, 40);
    Button checkBlockedBackBtn("Back", font, 440, 180, 120, 40);
    string checkBlockedInput, checkBlockedStatus;
    bool typingCheckBlocked = false;

    // View User Transactions UI (admin)
    sf::Text viewUserTransTitle(font);
    viewUserTransTitle.setString("User Transactions");
    viewUserTransTitle.setCharacterSize(28);
    viewUserTransTitle.setPosition(sf::Vector2f(250, 40));
    viewUserTransTitle.setFillColor(sf::Color::Black);

    sf::Text viewUserTransLabel(font);
    viewUserTransLabel.setString("Username:");
    viewUserTransLabel.setCharacterSize(22);
    viewUserTransLabel.setPosition(sf::Vector2f(100, 120));
    viewUserTransLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape viewUserTransBox(sf::Vector2f(300, 40));
    viewUserTransBox.setPosition(sf::Vector2f(300, 115));
    viewUserTransBox.setFillColor(sf::Color(230, 230, 230));
    viewUserTransBox.setOutlineColor(sf::Color::Black);
    viewUserTransBox.setOutlineThickness(2);

    sf::Text viewUserTransText(font);
    viewUserTransText.setString("");
    viewUserTransText.setCharacterSize(22);
    viewUserTransText.setPosition(sf::Vector2f(310, 120));
    viewUserTransText.setFillColor(sf::Color::Black);

    Button viewUserTransActionBtn("View", font, 300, 180, 120, 40);
    Button viewUserTransBackBtn("Back", font, 440, 180, 120, 40);
    string viewUserTransInput, viewUserTransStatus;
    bool typingViewUserTrans = false;
    vector<sf::Text> userTransEntries;

    // All Users' Balances UI (admin)
    sf::Text allUsersBalancesTitle(font);
    allUsersBalancesTitle.setString("All Users' Balances");
    allUsersBalancesTitle.setCharacterSize(28);
    allUsersBalancesTitle.setPosition(sf::Vector2f(250, 40));
    allUsersBalancesTitle.setFillColor(sf::Color::Black);
    vector<sf::Text> allUsersBalancesEntries;
    Button allUsersBalancesBackBtn("Back", font, 320, 500, 160, 40);

    // Check User Locked UI (admin)
    sf::Text checkLockedTitle(font);
    checkLockedTitle.setString("Check User Locked");
    checkLockedTitle.setCharacterSize(28);
    checkLockedTitle.setPosition(sf::Vector2f(250, 40));
    checkLockedTitle.setFillColor(sf::Color::Black);

    sf::Text checkLockedLabel(font);
    checkLockedLabel.setString("Username:");
    checkLockedLabel.setCharacterSize(22);
    checkLockedLabel.setPosition(sf::Vector2f(100, 120));
    checkLockedLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape checkLockedBox(sf::Vector2f(300, 40));
    checkLockedBox.setPosition(sf::Vector2f(300, 115));
    checkLockedBox.setFillColor(sf::Color(230, 230, 230));
    checkLockedBox.setOutlineColor(sf::Color::Black);
    checkLockedBox.setOutlineThickness(2);

    sf::Text checkLockedText(font);
    checkLockedText.setString("");
    checkLockedText.setCharacterSize(22);
    checkLockedText.setPosition(sf::Vector2f(310, 120));
    checkLockedText.setFillColor(sf::Color::Black);

    Button checkLockedActionBtn("Check", font, 300, 180, 120, 40);
    Button checkLockedBackBtn("Back", font, 440, 180, 120, 40);
    string checkLockedInput, checkLockedStatus;
    bool typingCheckLocked = false;

    // System Bank Balance UI (admin)
    sf::Text sysBankBalanceTitle(font);
    sysBankBalanceTitle.setString("System Bank Balance");
    sysBankBalanceTitle.setCharacterSize(28);
    sysBankBalanceTitle.setPosition(sf::Vector2f(250, 40));
    sysBankBalanceTitle.setFillColor(sf::Color::Black);
    sf::Text sysBankBalanceValue(font);
    sysBankBalanceValue.setCharacterSize(22);
    sysBankBalanceValue.setPosition(sf::Vector2f(250, 120));
    sysBankBalanceValue.setFillColor(sf::Color::Blue);
    Button sysBankBalanceBackBtn("Back", font, 320, 500, 160, 40);

    // Add a sidebar for admin actions
    sf::RectangleShape adminSidebar(sf::Vector2f(220, 600));
    adminSidebar.setPosition(sf::Vector2f(580, 0));
    adminSidebar.setFillColor(sf::Color(245, 248, 255));
    adminSidebar.setOutlineColor(sf::Color(100, 100, 200));
    adminSidebar.setOutlineThickness(2);

    sf::Text adminHeader(font);
    adminHeader.setString("Admin Panel");
    adminHeader.setCharacterSize(24);
    adminHeader.setStyle(sf::Text::Bold);
    adminHeader.setPosition(sf::Vector2f(600, 20));
    adminHeader.setFillColor(sf::Color(30, 90, 200));

    AppState state = AppState::LOGIN;

    vector<PendingRequest> requests;

    // --- Add these static variables at the top of main() or before the main loop ---
    static string suspendUserInput;
    static string suspendUserStatus;
    static bool typingSuspendUser = false;
    static Button suspendUserActionBtn("Suspend", font, 300, 180, 120, 40);
    static Button suspendUserBackBtn("Back", font, 440, 180, 120, 40);
    static string activateUserInput;
    static string activateUserStatus;
    static bool typingActivateUser = false;
    static Button activateUserActionBtn("Activate", font, 300, 180, 120, 40);
    static Button activateUserBackBtn("Back", font, 440, 180, 120, 40);
    static string adjustUserInput;
    static string adjustAmountInput;
    static string adjustUserStatus;
    static bool typingAdjustUser = false;
    static bool typingAdjustAmount = false;
    static Button adjustUserActionBtn("Adjust", font, 300, 250, 120, 40);
    static Button adjustUserBackBtn("Back", font, 440, 250, 120, 40);
    static string deleteUserInput;
    static string deleteUserStatus;
    static bool typingDeleteUser = false;
    static Button deleteUserActionBtn("Delete", font, 300, 180, 120, 40);
    static Button deleteUserBackBtn("Back", font, 440, 180, 120, 40);
    //static string addUserInput, addUserPassInput, addUserStatus;
    static bool typingAddUser = false, typingAddUserPass = false;
    //static Button addUserActionBtn("Add", font, 300, 220, 120, 40);
   // static Button addUserBackBtn("Back", font, 440, 220, 120, 40);
   // static string editUserInput, editUserNewUserInput, editUserNewPassInput, editUserStatus;
    static bool typingEditUser = false, typingEditUserNewUser = false, typingEditUserNewPass = false;
    //static Button editUserActionBtn("Edit", font, 300, 280, 120, 40);
   // static Button editUserBackBtn("Back", font, 440, 280, 120, 40);

    // Add these UI elements after the other UI declarations
    // Add User UI
    sf::Text addUserTitle(font);
    addUserTitle.setString("Add New User");
    addUserTitle.setCharacterSize(28);
    addUserTitle.setPosition(sf::Vector2f(250, 40));
    addUserTitle.setFillColor(sf::Color::Black);

    sf::Text addUserUsernameLabel(font);
    addUserUsernameLabel.setString("Username:");
    addUserUsernameLabel.setCharacterSize(22);
    addUserUsernameLabel.setPosition(sf::Vector2f(100, 120));
    addUserUsernameLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape addUserUsernameBox(sf::Vector2f(300, 40));
    addUserUsernameBox.setPosition(sf::Vector2f(300, 115));
    addUserUsernameBox.setFillColor(sf::Color(230, 230, 230));
    addUserUsernameBox.setOutlineColor(sf::Color::Black);
    addUserUsernameBox.setOutlineThickness(2);

    sf::Text addUserPasswordLabel(font);
    addUserPasswordLabel.setString("Password:");
    addUserPasswordLabel.setCharacterSize(22);
    addUserPasswordLabel.setPosition(sf::Vector2f(100, 180));
    addUserPasswordLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape addUserPasswordBox(sf::Vector2f(300, 40));
    addUserPasswordBox.setPosition(sf::Vector2f(300, 175));
    addUserPasswordBox.setFillColor(sf::Color(230, 230, 230));
    addUserPasswordBox.setOutlineColor(sf::Color::Black);
    addUserPasswordBox.setOutlineThickness(2);

    sf::Text addUserUsernameText(font);
    addUserUsernameText.setString("");
    addUserUsernameText.setCharacterSize(22);
    addUserUsernameText.setPosition(sf::Vector2f(310, 120));
    addUserUsernameText.setFillColor(sf::Color::Black);

    sf::Text addUserPasswordText(font);
    addUserPasswordText.setString("");
    addUserPasswordText.setCharacterSize(22);
    addUserPasswordText.setPosition(sf::Vector2f(310, 180));
    addUserPasswordText.setFillColor(sf::Color::Black);

    Button addUserActionBtn("Add User", font, 300, 240, 120, 40);
    Button addUserBackBtn("Back", font, 440, 240, 120, 40);

    // Edit User UI
    sf::Text editUserTitle(font);
    editUserTitle.setString("Edit User");
    editUserTitle.setCharacterSize(28);
    editUserTitle.setPosition(sf::Vector2f(250, 40));
    editUserTitle.setFillColor(sf::Color::Black);

    sf::Text editUserOldUsernameLabel(font);
    editUserOldUsernameLabel.setString("Current Username:");
    editUserOldUsernameLabel.setCharacterSize(22);
    editUserOldUsernameLabel.setPosition(sf::Vector2f(100, 120));
    editUserOldUsernameLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape editUserOldUsernameBox(sf::Vector2f(300, 40));
    editUserOldUsernameBox.setPosition(sf::Vector2f(300, 115));
    editUserOldUsernameBox.setFillColor(sf::Color(230, 230, 230));
    editUserOldUsernameBox.setOutlineColor(sf::Color::Black);
    editUserOldUsernameBox.setOutlineThickness(2);

    sf::Text editUserNewUsernameLabel(font);
    editUserNewUsernameLabel.setString("New Username:");
    editUserNewUsernameLabel.setCharacterSize(22);
    editUserNewUsernameLabel.setPosition(sf::Vector2f(100, 180));
    editUserNewUsernameLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape editUserNewUsernameBox(sf::Vector2f(300, 40));
    editUserNewUsernameBox.setPosition(sf::Vector2f(300, 175));
    editUserNewUsernameBox.setFillColor(sf::Color(230, 230, 230));
    editUserNewUsernameBox.setOutlineColor(sf::Color::Black);
    editUserNewUsernameBox.setOutlineThickness(2);

    sf::Text editUserNewPasswordLabel(font);
    editUserNewPasswordLabel.setString("New Password:");
    editUserNewPasswordLabel.setCharacterSize(22);
    editUserNewPasswordLabel.setPosition(sf::Vector2f(100, 240));
    editUserNewPasswordLabel.setFillColor(sf::Color::Black);

    sf::RectangleShape editUserNewPasswordBox(sf::Vector2f(300, 40));
    editUserNewPasswordBox.setPosition(sf::Vector2f(300, 235));
    editUserNewPasswordBox.setFillColor(sf::Color(230, 230, 230));
    editUserNewPasswordBox.setOutlineColor(sf::Color::Black);
    editUserNewPasswordBox.setOutlineThickness(2);

    sf::Text editUserOldUsernameText(font);
    editUserOldUsernameText.setString("");
    editUserOldUsernameText.setCharacterSize(22);
    editUserOldUsernameText.setPosition(sf::Vector2f(310, 120));
    editUserOldUsernameText.setFillColor(sf::Color::Black);

    sf::Text editUserNewUsernameText(font);
    editUserNewUsernameText.setString("");
    editUserNewUsernameText.setCharacterSize(22);
    editUserNewUsernameText.setPosition(sf::Vector2f(310, 180));
    editUserNewUsernameText.setFillColor(sf::Color::Black);

    sf::Text editUserNewPasswordText(font);
    editUserNewPasswordText.setString("");
    editUserNewPasswordText.setCharacterSize(22);
    editUserNewPasswordText.setPosition(sf::Vector2f(310, 240));
    editUserNewPasswordText.setFillColor(sf::Color::Black);

    Button editUserActionBtn("Save Changes", font, 300, 300, 120, 40);
    Button editUserBackBtn("Back", font, 440, 300, 120, 40);

    // Add these variables for state tracking
    string addUserUsernameInput, addUserPasswordInput;
    string editUserOldUsernameInput, editUserNewUsernameInput, editUserNewPasswordInput;
    bool typingAddUserUsername = false, typingAddUserPassword = false;
    bool typingEditUserOldUsername = false, typingEditUserNewUsername = false, typingEditUserNewPassword = false;
    string addUserStatus, editUserStatus;

    while (window.isOpen()) {
        optional<sf::Event> optEvent = window.pollEvent();
        if (optEvent) {
            const sf::Event& event = *optEvent;
            // Add this line to define mousePos for all .update(mousePos) calls
            sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
            
            if (event.is<sf::Event::Closed>())
                window.close();

            if (state == AppState::LOGIN || state == AppState::REGISTER) {
                // Handle text input
                if (event.is<sf::Event::TextEntered>()) {
                    const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                    if (textEvent) {
                        if (textEvent->unicode == '\b') { // Backspace
                            if (typingUsername && !usernameInput.empty())
                                usernameInput.pop_back();
                            else if (!typingUsername && !passwordInput.empty())
                                passwordInput.pop_back();
                        }
                        else if (textEvent->unicode == '\t') { // Tab to switch fields
                            typingUsername = !typingUsername;
                        }
                        else if (textEvent->unicode == 13) { // Enter key
                            try {
                                if (state == AppState::LOGIN) {
                                    if (wallet.login(usernameInput, passwordInput)) {
                                        state = AppState::DASHBOARD;
                                        statusText.setString("");
                                    }
                                    else {
                                        statusText.setString("Invalid username or password!");
                                    }
                                }
                                else if (state == AppState::REGISTER) {
                                    if (wallet.registerUser(usernameInput, passwordInput)) {
                                        statusText.setString("Registration successful! Please log in.");
                                        state = AppState::LOGIN;
                                    }
                                    else {
                                        statusText.setString("Registration failed! Username may exist.");
                                    }
                                }
                            }
                            catch (const exception& ex) {
                                statusText.setString(ex.what());
                            }
                        }
                        else if (textEvent->unicode >= 32 && textEvent->unicode < 127) { // Printable ASCII
                            if (typingUsername)
                                usernameInput += static_cast<char>(textEvent->unicode);
                            else
                                passwordInput += static_cast<char>(textEvent->unicode);
                        }
                    }
                }
                // Mouse click for input focus and buttons
                if (event.is<sf::Event::MouseButtonPressed>()) {
                    const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                    if (mouseEvent) {
                        if (usernameBox.getGlobalBounds().contains(mousePos)) typingUsername = true;
                        if (passwordBox.getGlobalBounds().contains(mousePos)) typingUsername = false;
                        if (loginBtn.isClicked(mousePos)) {
                            try {
                                if (wallet.login(usernameInput, passwordInput)) {
                                    state = AppState::DASHBOARD;
                                    statusText.setString("");
                                }
                                else {
                                    statusText.setString("Invalid username or password!");
                                }
                            }
                            catch (const exception& ex) {
                                statusText.setString(ex.what());
                            }
                        }
                        if (registerBtn.isClicked(mousePos)) {
                            try {
                                if (state == AppState::LOGIN) {
                                    state = AppState::REGISTER;
                                    statusText.setString("Register a new account:");
                                }
                                else {
                                    if (wallet.registerUser(usernameInput, passwordInput)) {
                                        statusText.setString("Registration successful! Please log in.");
                                        state = AppState::LOGIN;
                                    }
                                    else {
                                        statusText.setString("Registration failed! Username may exist.");
                                    }
                                }
                            }
                            catch (const exception& ex) {
                                statusText.setString(ex.what());
                            }
                        }
                    }
                }
            }
            else if (state == AppState::DASHBOARD) {
                // Update button hover states
                if (dashboardScreen == DashboardScreen::MAIN) {
                    sendMoneyBtn.update(mousePos);
                    viewHistoryBtn.update(mousePos);
                    requestMoneyBtn.update(mousePos);
                    pendingRequestsBtn.update(mousePos);
                    changePasswordBtn.update(mousePos);
                    notificationsBtn.update(mousePos);
                    topRecipientsBtn.update(mousePos);
                    logoutBtn.update(mousePos);
                    addFriendBtn.update(mousePos);
                    removeFriendBtn.update(mousePos);
                    viewFriendsBtn.update(mousePos);
                    blockUserBtn.update(mousePos);
                    unblockUserBtn.update(mousePos);
                    checkBlockedBtn.update(mousePos);
                    if (wallet.isAdmin()) {
                        listUsersBtn.update(mousePos);
                        suspendUserBtn.update(mousePos);
                        activateUserBtn.update(mousePos);
                        adjustBalanceBtn.update(mousePos);
                        deleteUserBtn.update(mousePos);
                        addUserBtn.update(mousePos);
                        editUserBtn.update(mousePos);
                        viewUserTransBtn.update(mousePos);
                    }
                }
                else if (dashboardScreen == DashboardScreen::SEND_MONEY) {
                    sendBtn.update(mousePos);
                    sendBackBtn.update(mousePos);
                }
                else if (dashboardScreen == DashboardScreen::VIEW_HISTORY) {
                    historyBackBtn.update(mousePos);
                }
                else if (dashboardScreen == DashboardScreen::REQUEST_MONEY) {
                    // Handle mouse clicks for focus and buttons
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            if (senderBox.getGlobalBounds().contains(clickPos)) {
                                typingSender = true;
                                typingReqAmount = false;
                                typingReqDesc = false;
                            } else if (reqAmountBox.getGlobalBounds().contains(clickPos)) {
                                typingSender = false;
                                typingReqAmount = true;
                                typingReqDesc = false;
                            } else if (reqDescBox.getGlobalBounds().contains(clickPos)) {
                                typingSender = false;
                                typingReqAmount = false;
                                typingReqDesc = true;
                            } else if (reqBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                                typingSender = typingReqAmount = typingReqDesc = false;
                            } else if (reqSendBtn.isClicked(clickPos)) {
                                try {
                                    double amt = stod(reqAmountInput);
                                    if (wallet.requestMoney(senderInput, amt, reqDescInput)) {
                                        requestMoneyStatus = "Request sent!";
                                        senderInput.clear();
                                        reqAmountInput.clear();
                                        reqDescInput.clear();
                                    } else {
                                        requestMoneyStatus = "Failed to send request.";
                                    }
                                } catch (const exception& ex) {
                                    requestMoneyStatus = ex.what();
                                }
                            }
                        }
                    }
                    // Handle text input for focused field
                    if (event.is<sf::Event::TextEntered>()) {
                        const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                        if (textEvent) {
                            if (typingSender) {
                                if (textEvent->unicode == '\b' && !senderInput.empty()) {
                                    senderInput.pop_back();
                                } else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                    senderInput += static_cast<char>(textEvent->unicode);
                                }
                            } else if (typingReqAmount) {
                                if (textEvent->unicode == '\b' && !reqAmountInput.empty()) {
                                    reqAmountInput.pop_back();
                                } else if ((textEvent->unicode >= '0' && textEvent->unicode <= '9') || textEvent->unicode == '.') {
                                    reqAmountInput += static_cast<char>(textEvent->unicode);
                                }
                            } else if (typingReqDesc) {
                                if (textEvent->unicode == '\b' && !reqDescInput.empty()) {
                                    reqDescInput.pop_back();
                                } else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                    reqDescInput += static_cast<char>(textEvent->unicode);
                                }
                            }
                        }
                    }
                }
                else if (dashboardScreen == DashboardScreen::PENDING_REQUESTS) {
                    approveBtns.clear();
                    rejectBtns.clear();
                    pendingEntries.clear();
                    requests = wallet.getPendingRequests();
                    float y = 100;
                    for (const auto& req : requests) {
                        sf::Text entry(font);
                        entry.setString(req.requesterId + " requests $" + to_string(req.amount) + " - " + req.description);
                        entry.setCharacterSize(18);
                        entry.setPosition(sf::Vector2f(60, y));
                        entry.setFillColor(sf::Color::Black);
                        pendingEntries.push_back(entry);
                        approveBtns.emplace_back("Approve", font, 500, y, 100, 30);
                        rejectBtns.emplace_back("Reject", font, 610, y, 100, 30);
                        y += 40;
                    }
                    pendingBackBtn.update(mousePos);
                    for (auto& btn : approveBtns) btn.update(mousePos);
                    for (auto& btn : rejectBtns) btn.update(mousePos);
                }
                else if (dashboardScreen == DashboardScreen::CHANGE_PASSWORD) {
                    // Handle mouse clicks for focus and buttons
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            if (oldPassBox.getGlobalBounds().contains(clickPos)) {
                                typingOldPass = true; 
                                typingNewPass = false;
                            } else if (newPassBox.getGlobalBounds().contains(clickPos)) {
                                typingOldPass = false; 
                                typingNewPass = true;
                            } else if (changePassBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                                typingOldPass = typingNewPass = false;
                            }
                        }
                    }
                    // Handle text input for focused field
                    if (event.is<sf::Event::TextEntered>()) {
                        const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                        if (textEvent) {
                            if (typingOldPass) {
                                if (textEvent->unicode == '\b' && !oldPassInput.empty()) {
                                    oldPassInput.pop_back();
                                } else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                    oldPassInput += static_cast<char>(textEvent->unicode);
                                }
                            } else if (typingNewPass) {
                                if (textEvent->unicode == '\b' && !newPassInput.empty()) {
                                    newPassInput.pop_back();
                                } else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                    newPassInput += static_cast<char>(textEvent->unicode);
                                }
                            }
                        }
                    }
                }
                else if (dashboardScreen == DashboardScreen::NOTIFICATIONS) {
                    notifBackBtn.update(mousePos);
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            if (notifBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                                notifEntries.clear(); // Optional: clear so it reloads next time
                            }
                        }
                    }
                }
                else if (dashboardScreen == DashboardScreen::TOP_RECIPIENTS) {
                    topRecEntries.clear();
                    auto topRecs = wallet.getTopRecipients();
                    float y = 100;
                    for (const auto& rec : topRecs) {
                        sf::Text entry(font);
                        entry.setString(rec.first + " - " + to_string(rec.second) + " times");
                        entry.setCharacterSize(18);
                        entry.setPosition(sf::Vector2f(60, y));
                        entry.setFillColor(sf::Color::Black);
                        topRecEntries.push_back(entry);
                        y += 30;
                    }
                    topRecBackBtn.update(mousePos);
                }
                else if (dashboardScreen == DashboardScreen::ADD_FRIEND) {
                    addFriendActionBtn.update(mousePos);
                    addFriendBackBtn.update(mousePos);
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            if (addFriendBox.getGlobalBounds().contains(clickPos)) {
                                typingAddFriend = true;
                            }
                            else if (addFriendActionBtn.isClicked(clickPos)) {
                                try {
                                    /*if (wallet.addFriend(addFriendInput)) {
                                        addFriendStatus = "Friend added!";
                                    }
                                    else {
                                        addFriendStatus = "Failed to add friend.";
                                    }*/
                                }
                                catch (const exception& ex) {
                                    addFriendStatus = ex.what();
                                }
                            }
                            else if (addFriendBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                            }
                        }
                    }
                    if (event.is<sf::Event::TextEntered>()) {
                        const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                        if (textEvent && typingAddFriend) {
                            if (textEvent->unicode == '\b' && !addFriendInput.empty()) {
                                addFriendInput.pop_back();
                            }
                            else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                addFriendInput += static_cast<char>(textEvent->unicode);
                            }
                        }
                    }
                }
                else if (dashboardScreen == DashboardScreen::REMOVE_FRIEND) {
                    removeFriendActionBtn.update(mousePos);
                    removeFriendBackBtn.update(mousePos);
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            if (removeFriendBox.getGlobalBounds().contains(clickPos)) {
                                typingRemoveFriend = true;
                            }
                            else if (removeFriendActionBtn.isClicked(clickPos)) {
                                try {
                                    /*if (wallet.removeFriend(removeFriendInput)) {
                                        removeFriendStatus = "Friend removed!";
                                    }
                                    else {
                                        removeFriendStatus = "Failed to remove friend.";
                                    }*/
                                }
                                catch (const exception& ex) {
                                    removeFriendStatus = ex.what();
                                }
                            }
                            else if (removeFriendBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                            }
                        }
                    }
                    if (event.is<sf::Event::TextEntered>()) {
                        const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                        if (textEvent && typingRemoveFriend) {
                            if (textEvent->unicode == '\b' && !removeFriendInput.empty()) {
                                removeFriendInput.pop_back();
                            }
                            else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                removeFriendInput += static_cast<char>(textEvent->unicode);
                            }
                        }
                    }
                }
                else if (dashboardScreen == DashboardScreen::VIEW_FRIENDS) {
                    viewFriendsBackBtn.update(mousePos);
                }
                else if (dashboardScreen == DashboardScreen::BLOCK_USER) {
                    blockUserActionBtn.update(mousePos);
                    blockUserBackBtn.update(mousePos);
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            if (blockUserBox.getGlobalBounds().contains(clickPos)) {
                                typingBlockUser = true;
                            }
                            else if (blockUserActionBtn.isClicked(clickPos)) {
                                try {
                                    /*if (wallet.blockUser(blockUserInput)) {
                                        blockUserStatus = "User blocked!";
                                    }
                                    else {
                                        blockUserStatus = "Failed to block user.";
                                    }*/
                                }
                                catch (const exception& ex) {
                                    blockUserStatus = ex.what();
                                }
                            }
                            else if (blockUserBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                            }
                        }
                    }
                    if (event.is<sf::Event::TextEntered>()) {
                        const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                        if (textEvent && typingBlockUser) {
                            if (textEvent->unicode == '\b' && !blockUserInput.empty()) {
                                blockUserInput.pop_back();
                            }
                            else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                blockUserInput += static_cast<char>(textEvent->unicode);
                            }
                        }
                    }
                }
                else if (dashboardScreen == DashboardScreen::UNBLOCK_USER) {
                    unblockUserActionBtn.update(mousePos);
                    unblockUserBackBtn.update(mousePos);
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            if (unblockUserBox.getGlobalBounds().contains(clickPos)) {
                                typingUnblockUser = true;
                            }
                            else if (unblockUserActionBtn.isClicked(clickPos)) {
                                try {
                                    /*if (wallet.unblockUser(unblockUserInput)) {
                                        unblockUserStatus = "User unblocked!";
                                    }
                                    else {
                                        unblockUserStatus = "Failed to unblock user.";
                                    }*/
                                }
                                catch (const exception& ex) {
                                    unblockUserStatus = ex.what();
                                }
                            }
                            else if (unblockUserBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                            }
                        }
                    }
                    if (event.is<sf::Event::TextEntered>()) {
                        const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                        if (textEvent && typingUnblockUser) {
                            if (textEvent->unicode == '\b' && !unblockUserInput.empty()) {
                                unblockUserInput.pop_back();
                            }
                            else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                unblockUserInput += static_cast<char>(textEvent->unicode);
                            }
                        }
                    }
                }
                else if (dashboardScreen == DashboardScreen::CHECK_BLOCKED) {
                    checkBlockedActionBtn.update(mousePos);
                    checkBlockedBackBtn.update(mousePos);
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            if (checkBlockedBox.getGlobalBounds().contains(clickPos)) {
                                typingCheckBlocked = true;
                            }
                            else if (checkBlockedActionBtn.isClicked(clickPos)) {
                                try {
                                    /*if (wallet.isBlocked(checkBlockedInput)) {
                                        checkBlockedStatus = "User is blocked!";
                                    }
                                    else {
                                        checkBlockedStatus = "User is not blocked.";
                                    }*/
                                }
                                catch (const exception& ex) {
                                    checkBlockedStatus = ex.what();
                                }
                            }
                            else if (checkBlockedBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                            }
                        }
                    }
                    if (event.is<sf::Event::TextEntered>()) {
                        const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                        if (textEvent && typingCheckBlocked) {
                            if (textEvent->unicode == '\b' && !checkBlockedInput.empty()) {
                                checkBlockedInput.pop_back();
                            }
                            else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                checkBlockedInput += static_cast<char>(textEvent->unicode);
                            }
                        }
                    }
                }
                else if (dashboardScreen == DashboardScreen::VIEW_USER_TRANS) {
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            if (viewUserTransBox.getGlobalBounds().contains(clickPos)) {
                                typingViewUserTrans = true;
                            }
                            else if (viewUserTransActionBtn.isClicked(clickPos)) {
                                try {
                                    userTransEntries.clear();
                                    auto trans = wallet.getUserTransactions(viewUserTransInput);
                                    float y = 260; // Start below the form
                                    for (const auto& t : trans) {
                                        sf::Text entry(font);
                                        entry.setString(t.toString());
                                        entry.setCharacterSize(18);
                                        entry.setPosition(sf::Vector2f(100, y));
                                        entry.setFillColor(sf::Color::Black);
                                        userTransEntries.push_back(entry);
                                        y += 30;
                                    }
                                   //viewUserTransStatus = "Transactions retrieved!";
                                }
                                catch (const exception& ex) {
                                    viewUserTransStatus = ex.what();
                                }
                            }
                            else if (viewUserTransBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                            }
                        }
                    }
                    if (event.is<sf::Event::TextEntered>()) {
                        const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                        if (textEvent && typingViewUserTrans) {
                            if (textEvent->unicode == '\b' && !viewUserTransInput.empty()) {
                                viewUserTransInput.pop_back();
                            }
                            else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                viewUserTransInput += static_cast<char>(textEvent->unicode);
                            }
                        }
                    }
                }
                else if (dashboardScreen == DashboardScreen::ALL_USERS_BALANCES) {
                    allUsersBalancesBackBtn.update(mousePos);
                }
                else if (dashboardScreen == DashboardScreen::CHECK_LOCKED) {
                    checkLockedActionBtn.update(mousePos);
                    checkLockedBackBtn.update(mousePos);
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            if (checkLockedBox.getGlobalBounds().contains(clickPos)) {
                                typingCheckLocked = true;
                            }
                            else if (checkLockedActionBtn.isClicked(clickPos)) {
                                try {
                                    if (wallet.isUserLocked(checkLockedInput)) {
                                        checkLockedStatus = "User is locked!";
                                    }
                                    else {
                                        checkLockedStatus = "User is not locked.";
                                    }
                                }
                                catch (const exception& ex) {
                                    checkLockedStatus = ex.what();
                                }
                            }
                            else if (checkLockedBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                            }
                        }
                    }
                    if (event.is<sf::Event::TextEntered>()) {
                        const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                        if (textEvent && typingCheckLocked) {
                            if (textEvent->unicode == '\b' && !checkLockedInput.empty()) {
                                checkLockedInput.pop_back();
                            }
                            else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                checkLockedInput += static_cast<char>(textEvent->unicode);
                            }
                        }
                    }
                }
                else if (dashboardScreen == DashboardScreen::SYS_BANK_BALANCE) {
                    sysBankBalanceBackBtn.update(mousePos);
                }
                else if (dashboardScreen == DashboardScreen::LIST_USERS) {
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            if (allUsersBalancesBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                            }
                        }
                    }
                }
                else if (dashboardScreen == DashboardScreen::SUSPEND_USER) {
                    // --- In the main event loop, add this event handling for SUSPEND_USER ---
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            sf::RectangleShape box(sf::Vector2f(300, 40));
                            box.setPosition(sf::Vector2f(300, 115));
                            if (box.getGlobalBounds().contains(clickPos)) {
                                typingSuspendUser = true;
                            } else if (suspendUserActionBtn.isClicked(clickPos)) {
                                try {
                                    if (wallet.suspendUser(suspendUserInput)) {
                                        suspendUserStatus = "User suspended!";
                                    } else {
                                        suspendUserStatus = "Failed to suspend user.";
                                    }
                                } catch (const exception& ex) {
                                    suspendUserStatus = ex.what();
                                }
                            } else if (suspendUserBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                                suspendUserInput.clear();
                                suspendUserStatus.clear();
                                typingSuspendUser = false;
                            }
                        }
                    }
                    if (event.is<sf::Event::TextEntered>()) {
                        const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                        if (textEvent && typingSuspendUser) {
                            if (textEvent->unicode == '\b' && !suspendUserInput.empty()) {
                                suspendUserInput.pop_back();
                            } else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                suspendUserInput += static_cast<char>(textEvent->unicode);
                            }
                        }
                    }
                }
                else if (dashboardScreen == DashboardScreen::ACTIVATE_USER) {
                    // --- In the main event loop, add this event handling for ACTIVATE_USER ---
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            sf::RectangleShape box(sf::Vector2f(300, 40));
                            box.setPosition(sf::Vector2f(300, 115));
                            if (box.getGlobalBounds().contains(clickPos)) {
                                typingActivateUser = true;
                            } else if (activateUserActionBtn.isClicked(clickPos)) {
                                try {
                                    if (wallet.activateUser(activateUserInput)) {
                                        activateUserStatus = "User activated!";
                                    } else {
                                        activateUserStatus = "Failed to activate user.";
                                    }
                                } catch (const exception& ex) {
                                    activateUserStatus = ex.what();
                                }
                            } else if (activateUserBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                                activateUserInput.clear();
                                activateUserStatus.clear();
                                typingActivateUser = false;
                            }
                        }
                    }
                    if (event.is<sf::Event::TextEntered>()) {
                        const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                        if (textEvent && typingActivateUser) {
                            if (textEvent->unicode == '\b' && !activateUserInput.empty()) {
                                activateUserInput.pop_back();
                            } else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                activateUserInput += static_cast<char>(textEvent->unicode);
                            }
                        }
                    }
                }
                else if (dashboardScreen == DashboardScreen::ADJUST_BALANCE) {
                    // --- In the main event loop, add this event handling for ADJUST_BALANCE ---
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            sf::RectangleShape userBox(sf::Vector2f(300, 40));
                            userBox.setPosition(sf::Vector2f(300, 115));
                            sf::RectangleShape amountBox(sf::Vector2f(300, 40));
                            amountBox.setPosition(sf::Vector2f(300, 175));
                            if (userBox.getGlobalBounds().contains(clickPos)) {
                                typingAdjustUser = true;
                                typingAdjustAmount = false;
                            } else if (amountBox.getGlobalBounds().contains(clickPos)) {
                                typingAdjustUser = false;
                                typingAdjustAmount = true;
                            } else if (adjustUserActionBtn.isClicked(clickPos)) {
                                try {
                                    double amt = stod(adjustAmountInput);
                                    if (wallet.adjustBalance(adjustUserInput, amt)) {
                                        adjustUserStatus = "Balance adjusted!";
                                    } else {
                                        adjustUserStatus = "Failed to adjust balance.";
                                    }
                                } catch (const exception& ex) {
                                    adjustUserStatus = ex.what();
                                }
                            } else if (adjustUserBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                                adjustUserInput.clear();
                                adjustAmountInput.clear();
                                adjustUserStatus.clear();
                                typingAdjustUser = typingAdjustAmount = false;
                            }
                        }
                    }
                    if (event.is<sf::Event::TextEntered>()) {
                        const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                        if (textEvent) {
                            if (typingAdjustUser) {
                                if (textEvent->unicode == '\b' && !adjustUserInput.empty()) {
                                    adjustUserInput.pop_back();
                                } else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                    adjustUserInput += static_cast<char>(textEvent->unicode);
                                }
                            } else if (typingAdjustAmount) {
                                if (textEvent->unicode == '\b' && !adjustAmountInput.empty()) {
                                    adjustAmountInput.pop_back();
                                } else if ((textEvent->unicode >= '0' && textEvent->unicode <= '9') || textEvent->unicode == '.' || textEvent->unicode == '-') {
                                    adjustAmountInput += static_cast<char>(textEvent->unicode);
                                }
                            }
                        }
                    }
                }
                else if (dashboardScreen == DashboardScreen::DELETE_USER) {
                    // --- In the main event loop, add this event handling for DELETE_USER ---
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            sf::RectangleShape userBox(sf::Vector2f(300, 40));
                            userBox.setPosition(sf::Vector2f(300, 115));
                            if (userBox.getGlobalBounds().contains(clickPos)) {
                                typingDeleteUser = true;
                            } else if (deleteUserActionBtn.isClicked(clickPos)) {
                                try {
                                    if (wallet.deleteUser(deleteUserInput)) {
                                        deleteUserStatus = "User deleted!";
                                    } else {
                                        deleteUserStatus = "Failed to delete user.";
                                    }
                                } catch (const exception& ex) {
                                    deleteUserStatus = ex.what();
                                }
                            } else if (deleteUserBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                                deleteUserInput.clear();
                                deleteUserStatus.clear();
                                typingDeleteUser = false;
                            }
                        }
                    }
                    if (event.is<sf::Event::TextEntered>()) {
                        const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                        if (textEvent && typingDeleteUser) {
                            if (textEvent->unicode == '\b' && !deleteUserInput.empty()) {
                                deleteUserInput.pop_back();
                            } else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                deleteUserInput += static_cast<char>(textEvent->unicode);
                            }
                        }
                    }
                }
                else if (dashboardScreen == DashboardScreen::UNLOCK_USER) {
                    sf::Text title(font);
                    title.setString("Unlock User");
                    title.setCharacterSize(28);
                    title.setPosition(sf::Vector2f(250, 40));
                    title.setFillColor(sf::Color::Black);
                    window.draw(title);
                    allUsersBalancesBackBtn.draw(window);
                }
                else if (dashboardScreen == DashboardScreen::ADD_USER) {
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            if (addUserUsernameBox.getGlobalBounds().contains(clickPos)) {
                                typingAddUserUsername = true;
                                typingAddUserPassword = false;
                            } else if (addUserPasswordBox.getGlobalBounds().contains(clickPos)) {
                                typingAddUserUsername = false;
                                typingAddUserPassword = true;
                            } else {
                                typingAddUserUsername = false;
                                typingAddUserPassword = false;
                            }
                            if (addUserActionBtn.isClicked(clickPos)) {
                                try {
                                    if (wallet.adminAddUser(addUserUsernameInput, addUserPasswordInput)) {
                                        addUserStatus = "User added successfully!";
                                        addUserUsernameInput.clear();
                                        addUserPasswordInput.clear();
                                    } else {
                                        addUserStatus = "Failed to add user.";
                                    }
                                } catch (const exception& ex) {
                                    addUserStatus = ex.what();
                                }
                            }
                            if (addUserBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                                addUserUsernameInput.clear();
                                addUserPasswordInput.clear();
                                addUserStatus.clear();
                                typingAddUserUsername = false;
                                typingAddUserPassword = false;
                            }
                        }
                    }
                    if (event.is<sf::Event::TextEntered>()) {
                        const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                        if (textEvent) {
                            if (typingAddUserUsername) {
                                if (textEvent->unicode == '\b' && !addUserUsernameInput.empty()) {
                                    addUserUsernameInput.pop_back();
                                } else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                    addUserUsernameInput += static_cast<char>(textEvent->unicode);
                                }
                            } else if (typingAddUserPassword) {
                                if (textEvent->unicode == '\b' && !addUserPasswordInput.empty()) {
                                    addUserPasswordInput.pop_back();
                                } else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                    addUserPasswordInput += static_cast<char>(textEvent->unicode);
                                }
                            }
                        }
                    }
                }
                else if (dashboardScreen == DashboardScreen::EDIT_USER) {
                    if (event.is<sf::Event::MouseButtonPressed>()) {
                        const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                        if (mouseEvent) {
                            sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            if (editUserOldUsernameBox.getGlobalBounds().contains(clickPos)) {
                                typingEditUserOldUsername = true;
                                typingEditUserNewUsername = false;
                                typingEditUserNewPassword = false;
                            } else if (editUserNewUsernameBox.getGlobalBounds().contains(clickPos)) {
                                typingEditUserOldUsername = false;
                                typingEditUserNewUsername = true;
                                typingEditUserNewPassword = false;
                            } else if (editUserNewPasswordBox.getGlobalBounds().contains(clickPos)) {
                                typingEditUserOldUsername = false;
                                typingEditUserNewUsername = false;
                                typingEditUserNewPassword = true;
                            } else {
                                typingEditUserOldUsername = false;
                                typingEditUserNewUsername = false;
                                typingEditUserNewPassword = false;
                            }
                            if (editUserActionBtn.isClicked(clickPos)) {
                                try {
                                    bool success = true;
                                    if (!editUserNewUsernameInput.empty()) {
                                        success &= wallet.adminEditUsername(editUserOldUsernameInput, editUserNewUsernameInput);
                                    }
                                    if (!editUserNewPasswordInput.empty()) {
                                        success &= wallet.adminEditPassword(editUserOldUsernameInput, editUserNewPasswordInput);
                                    }
                                    if (success) {
                                        editUserStatus = "User updated successfully!";
                                        editUserOldUsernameInput.clear();
                                        editUserNewUsernameInput.clear();
                                        editUserNewPasswordInput.clear();
                                    } else {
                                        editUserStatus = "Failed to update user.";
                                    }
                                } catch (const exception& ex) {
                                    editUserStatus = ex.what();
                                }
                            }
                            if (editUserBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                                editUserOldUsernameInput.clear();
                                editUserNewUsernameInput.clear();
                                editUserNewPasswordInput.clear();
                                editUserStatus.clear();
                                typingEditUserOldUsername = false;
                                typingEditUserNewUsername = false;
                                typingEditUserNewPassword = false;
                            }
                        }
                    }
                    if (event.is<sf::Event::TextEntered>()) {
                        const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                        if (textEvent) {
                            if (typingEditUserOldUsername) {
                                if (textEvent->unicode == '\b' && !editUserOldUsernameInput.empty()) {
                                    editUserOldUsernameInput.pop_back();
                                } else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                    editUserOldUsernameInput += static_cast<char>(textEvent->unicode);
                                }
                            } else if (typingEditUserNewUsername) {
                                if (textEvent->unicode == '\b' && !editUserNewUsernameInput.empty()) {
                                    editUserNewUsernameInput.pop_back();
                                } else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                    editUserNewUsernameInput += static_cast<char>(textEvent->unicode);
                                }
                            } else if (typingEditUserNewPassword) {
                                if (textEvent->unicode == '\b' && !editUserNewPasswordInput.empty()) {
                                    editUserNewPasswordInput.pop_back();
                                } else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                    editUserNewPasswordInput += static_cast<char>(textEvent->unicode);
                                }
                            }
                        }
                    }
                }

                // Handle events
                if (event.is<sf::Event::MouseButtonPressed>()) {
                    const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                    if (mouseEvent) {
                        sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                        if (dashboardScreen == DashboardScreen::MAIN) {
                            if (sendMoneyBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::SEND_MONEY;
                            else if (viewHistoryBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::VIEW_HISTORY;
                            else if (requestMoneyBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::REQUEST_MONEY;
                            else if (pendingRequestsBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::PENDING_REQUESTS;
                            else if (changePasswordBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::CHANGE_PASSWORD;
                            else if (notificationsBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::NOTIFICATIONS;
                            else if (topRecipientsBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::TOP_RECIPIENTS;
                            else if (wallet.isAdmin() && listUsersBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::LIST_USERS;
                            else if (wallet.isAdmin() && suspendUserBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::SUSPEND_USER;
                            else if (wallet.isAdmin() && activateUserBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::ACTIVATE_USER;
                            else if (wallet.isAdmin() && adjustBalanceBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::ADJUST_BALANCE;
                            else if (wallet.isAdmin() && deleteUserBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::DELETE_USER;
                            else if (wallet.isAdmin() && addUserBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::ADD_USER;
                            else if (wallet.isAdmin() && editUserBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::EDIT_USER;
                            else if (wallet.isAdmin() && viewUserTransBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::VIEW_USER_TRANS;
                            else if (wallet.isAdmin() && allUsersBalancesBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::ALL_USERS_BALANCES;
                            else if (wallet.isAdmin() && checkLockedBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::CHECK_LOCKED;
                            else if (wallet.isAdmin() && sysBankBalanceBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::SYS_BANK_BALANCE;
                            else if (wallet.isAdmin() && addUserBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::ADD_USER;
                            else if (wallet.isAdmin() && editUserBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::EDIT_USER;
                            else if (wallet.isAdmin() && viewUserTransBtn.isClicked(clickPos)) dashboardScreen = DashboardScreen::VIEW_USER_TRANS;
                            else if (logoutBtn.isClicked(clickPos)) {
                                wallet.logout();
                                state = AppState::LOGIN;
                                usernameInput.clear();
                                passwordInput.clear();
                                statusText.setString("");
                            }
                        }
                        else if (dashboardScreen == DashboardScreen::SEND_MONEY) {
                            if (recipientBox.getGlobalBounds().contains(clickPos)) {
                                typingRecipient = true;
                                typingAmount = false;
                            }
                            else if (amountBox.getGlobalBounds().contains(clickPos)) {
                                typingRecipient = false;
                                typingAmount = true;
                            }
                            else if (sendBtn.isClicked(clickPos)) {
                                try {
                                    double amt = stod(amountInput);
                                    if (wallet.sendMoney(recipientInput, amt)) {
                                        sendMoneyStatus = "Money sent successfully!";
                                    }
                                    else {
                                        sendMoneyStatus = "Failed to send money.";
                                    }
                                }
                                catch (const exception& ex) {
                                    sendMoneyStatus = ex.what();
                                }
                            }
                            else if (sendBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                            }
                        }
                        else if (dashboardScreen == DashboardScreen::VIEW_HISTORY) {
                            // Populate historyEntries every time this screen is shown
                            historyEntries.clear();
                            auto transactions = wallet.getTransactionHistory();
                            float y = 100;
                            for (const auto& t : transactions) {
                                sf::Text entry(font);
                                entry.setString(t.toString());
                                entry.setCharacterSize(18);
                                entry.setPosition(sf::Vector2f(60, y));
                                entry.setFillColor(sf::Color::Black);
                                historyEntries.push_back(entry);
                                y += 30;
                            }
                            if (historyBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                            }
                        }
                        else if (dashboardScreen == DashboardScreen::REQUEST_MONEY) {
                            // Mouse click for input focus
                            if (event.is<sf::Event::MouseButtonPressed>()) {
                                const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                                if (mouseEvent) {
                                    sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                            if (senderBox.getGlobalBounds().contains(clickPos)) {
                                        typingSender = true;
                                        typingReqAmount = false;
                                        typingReqDesc = false;
                            } else if (reqAmountBox.getGlobalBounds().contains(clickPos)) {
                                        typingSender = false;
                                        typingReqAmount = true;
                                        typingReqDesc = false;
                            } else if (reqDescBox.getGlobalBounds().contains(clickPos)) {
                                        typingSender = false;
                                        typingReqAmount = false;
                                        typingReqDesc = true;
                                    }
                                }
                            }
                            // Text input for focused field
                            if (event.is<sf::Event::TextEntered>()) {
                                const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                                if (textEvent) {
                                    if (typingSender) {
                                        if (textEvent->unicode == '\b' && !senderInput.empty()) {
                                            senderInput.pop_back();
                                        } else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                            senderInput += static_cast<char>(textEvent->unicode);
                                        }
                                    } else if (typingReqAmount) {
                                        if (textEvent->unicode == '\b' && !reqAmountInput.empty()) {
                                            reqAmountInput.pop_back();
                                        } else if ((textEvent->unicode >= '0' && textEvent->unicode <= '9') || textEvent->unicode == '.') {
                                            reqAmountInput += static_cast<char>(textEvent->unicode);
                                        }
                                    } else if (typingReqDesc) {
                                        if (textEvent->unicode == '\b' && !reqDescInput.empty()) {
                                            reqDescInput.pop_back();
                                        } else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                            reqDescInput += static_cast<char>(textEvent->unicode);
                                        }
                                    }
                                }
                            }
                        }
                        else if (dashboardScreen == DashboardScreen::PENDING_REQUESTS) {
                            for (size_t i = 0; i < approveBtns.size(); ++i) {
                                if (approveBtns[i].isClicked(clickPos)) {
                                    try {
                                        if (wallet.approvePendingRequest(requests[i].requesterId)) {
                                            pendingStatus = "Request approved!";
                                        }
                                        else {
                                            pendingStatus = "Failed to approve.";
                                        }
                                    }
                                    catch (const exception& ex) {
                                        pendingStatus = ex.what();
                                    }
                                }
                                if (rejectBtns[i].isClicked(clickPos)) {
                                    try {
                                        if (wallet.rejectPendingRequest(requests[i].requesterId)) {
                                            pendingStatus = "Request rejected!";
                                        }
                                        else {
                                            pendingStatus = "Failed to reject.";
                                        }
                                    }
                                    catch (const exception& ex) {
                                        pendingStatus = ex.what();
                                    }
                                }
                            }
                            if (pendingBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                            }
                        }
                        else if (dashboardScreen == DashboardScreen::CHANGE_PASSWORD) {
                            changePassBtn.update(mousePos);
                            changePassBackBtn.update(mousePos);
                            if (event.is<sf::Event::MouseButtonPressed>()) {
                                const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
                                if (mouseEvent) {
                                    sf::Vector2f clickPos = window.mapPixelToCoords(mouseEvent->position);
                                    if (oldPassBox.getGlobalBounds().contains(clickPos)) {
                                        typingOldPass = true;
                                        typingNewPass = false;
                                    }
                                    else if (newPassBox.getGlobalBounds().contains(clickPos)) {
                                        typingOldPass = false;
                                        typingNewPass = true;
                                    } else if (changePassBackBtn.isClicked(clickPos)) {
                                        dashboardScreen = DashboardScreen::MAIN;
                                        typingOldPass = typingNewPass = false;
                                    }
                                    else if (changePassBtn.isClicked(clickPos)) {
                                        try {
                                            if (wallet.changePassword(oldPassInput, newPassInput)) {
                                                changePassStatus = "Password changed!";
                                                oldPassInput.clear();
                                                newPassInput.clear();
                                            }
                                            else {
                                                changePassStatus = "Failed to change password.";
                                            }
                                        }
                                        catch (const exception& ex) {
                                            changePassStatus = ex.what();
                                        }
                                    }
                                    else if (changePassBackBtn.isClicked(clickPos)) {
                                        dashboardScreen = DashboardScreen::MAIN;
                                    }
                                }
                            }
                            if (event.is<sf::Event::TextEntered>()) {
                                const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                                if (textEvent) {
                                    if (typingOldPass) {
                                        if (textEvent->unicode == '\b' && !oldPassInput.empty()) {
                                            oldPassInput.pop_back();
                                        }
                                        else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                            oldPassInput += static_cast<char>(textEvent->unicode);
                                        }
                                    }
                                    else if (typingNewPass) {
                                        if (textEvent->unicode == '\b' && !newPassInput.empty()) {
                                            newPassInput.pop_back();
                                        }
                                        else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                            newPassInput += static_cast<char>(textEvent->unicode);
                                        }
                                    }
                                }
                            }
                        }
                        else if (dashboardScreen == DashboardScreen::NOTIFICATIONS) {
                            // Only draw, do NOT check for clicks here!
                            if (notifEntries.empty()) {
                                auto notifs = wallet.getNotifications();
                                float y = 100;
                                for (const auto& msg : notifs) {
                                    sf::Text entry(font);
                                    entry.setString(msg);
                                    entry.setCharacterSize(18);
                                    entry.setPosition(sf::Vector2f(60, y));
                                    entry.setFillColor(sf::Color::Black);
                                    notifEntries.push_back(entry);
                                    y += 30;
                                }
                            }
                            window.draw(notifTitle);
                            for (const auto& entry : notifEntries) window.draw(entry);
                            notifBackBtn.draw(window);
                        }
                        else if (dashboardScreen == DashboardScreen::TOP_RECIPIENTS) {
                            if (topRecBackBtn.isClicked(clickPos)) {
                                dashboardScreen = DashboardScreen::MAIN;
                            }
                        }
                    }
                }
                if (event.is<sf::Event::TextEntered>()) {
                    const auto* textEvent = event.getIf<sf::Event::TextEntered>();
                    if (textEvent) {
                        if (dashboardScreen == DashboardScreen::SEND_MONEY) {
                            if (typingRecipient) {
                                if (textEvent->unicode == '\b' && !recipientInput.empty()) {
                                    recipientInput.pop_back();
                                }
                                else if (textEvent->unicode >= 32 && textEvent->unicode < 127) {
                                    recipientInput += static_cast<char>(textEvent->unicode);
                                }
                            }
                            else if (typingAmount) {
                                if (textEvent->unicode == '\b' && !amountInput.empty()) {
                                    amountInput.pop_back();
                                }
                                else if ((textEvent->unicode >= '0' && textEvent->unicode <= '9') || textEvent->unicode == '.') {
                                    amountInput += static_cast<char>(textEvent->unicode);
                                }
                            }
                        }
                    }
                }
            }
        }

        // Update text fields
        usernameText.setString(usernameInput);
        passwordText.setString(string(passwordInput.size(), '*')); // Hide password

        // Update balance
        if (state == AppState::DASHBOARD) {
            char buf[64];
            snprintf(buf, sizeof(buf), "Balance: $%.2f", wallet.getBalance());
            balanceText.setString(buf);
        }

        window.clear(sf::Color(235, 240, 255));

        if (state == AppState::LOGIN || state == AppState::REGISTER) {
            window.draw(title);
            window.draw(usernameLabel);
            window.draw(passwordLabel);
            window.draw(usernameBox);
            window.draw(passwordBox);
            window.draw(usernameText);
            window.draw(passwordText);
            loginBtn.draw(window);
            registerBtn.draw(window);
            window.draw(statusText);
        }
        else if (state == AppState::DASHBOARD) {
            if (dashboardScreen == DashboardScreen::MAIN) {
                window.draw(dashboardTitle);
                // Display logged-in username
                sf::Text userDisplay(font);
                userDisplay.setString("Logged in as: " + wallet.getCurrentUsername());
                userDisplay.setCharacterSize(20);
                userDisplay.setFillColor(sf::Color(100, 100, 100));
                userDisplay.setPosition(sf::Vector2f(180, 80));
                window.draw(userDisplay);
                window.draw(balanceText);
                sendMoneyBtn.draw(window);
                viewHistoryBtn.draw(window);
                requestMoneyBtn.draw(window);
                pendingRequestsBtn.draw(window);
                changePasswordBtn.draw(window);
                notificationsBtn.draw(window);
                topRecipientsBtn.draw(window);
                addFriendBtn.draw(window);
                removeFriendBtn.draw(window);
                viewFriendsBtn.draw(window);
                blockUserBtn.draw(window);
                unblockUserBtn.draw(window);
                checkBlockedBtn.draw(window);
                logoutBtn.draw(window);
                if (wallet.isAdmin()) {
                    window.draw(adminSidebar);
                    window.draw(adminHeader);
                    listUsersBtn.draw(window);
                    suspendUserBtn.draw(window);
                    activateUserBtn.draw(window);
                    adjustBalanceBtn.draw(window);
                    deleteUserBtn.draw(window);
                    addUserBtn.draw(window);
                    editUserBtn.draw(window);
                    viewUserTransBtn.draw(window);
                }
            }
            else if (dashboardScreen == DashboardScreen::SEND_MONEY) {
                window.draw(sendMoneyTitle);
                window.draw(recipientLabel);
                window.draw(recipientBox);
                recipientText.setString(recipientInput);
                window.draw(recipientText);
                window.draw(amountLabel);
                window.draw(amountBox);
                amountText.setString(amountInput);
                window.draw(amountText);
                sendBtn.draw(window);
                sendBackBtn.draw(window);
                if (!sendMoneyStatus.empty()) {
                    sf::Text status(font);
                    status.setString(sendMoneyStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(220, 300));
                    window.draw(status);
                }
            }
            else if (dashboardScreen == DashboardScreen::VIEW_HISTORY) {
                // Populate historyEntries every time this screen is shown
                historyEntries.clear();
                auto transactions = wallet.getTransactionHistory();
                float y = 100;
                for (const auto& t : transactions) {
                    sf::Text entry(font);
                    entry.setString(t.toString());
                    entry.setCharacterSize(18);
                    entry.setPosition(sf::Vector2f(60, y));
                    entry.setFillColor(sf::Color::Black);
                    historyEntries.push_back(entry);
                    y += 30;
                }
                window.draw(historyTitle);
                for (const auto& entry : historyEntries) window.draw(entry);
                historyBackBtn.draw(window);
            }
            else if (dashboardScreen == DashboardScreen::REQUEST_MONEY) {
                window.draw(requestMoneyTitle);
                window.draw(senderLabel);
                window.draw(senderBox);
                senderText.setString(senderInput);
                window.draw(senderText);
                window.draw(reqAmountLabel);
                window.draw(reqAmountBox);
                reqAmountText.setString(reqAmountInput);
                window.draw(reqAmountText);
                window.draw(reqDescLabel);
                window.draw(reqDescBox);
                reqDescText.setString(reqDescInput);
                window.draw(reqDescText);
                reqSendBtn.draw(window);
                reqBackBtn.draw(window);
                if (!requestMoneyStatus.empty()) {
                    sf::Text status(font);
                    status.setString(requestMoneyStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(220, 360));
                    window.draw(status);
                }
            }
            else if (dashboardScreen == DashboardScreen::PENDING_REQUESTS) {
                window.draw(pendingTitle);
                for (const auto& entry : pendingEntries) window.draw(entry);
                for (auto& btn : approveBtns) btn.draw(window);
                for (auto& btn : rejectBtns) btn.draw(window);
                pendingBackBtn.draw(window);
                if (!pendingStatus.empty()) {
                    sf::Text status(font);
                    status.setString(pendingStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(220, 460));
                    window.draw(status);
                }
            }
            else if (dashboardScreen == DashboardScreen::CHANGE_PASSWORD) {
                window.draw(changePassTitle);
                window.draw(oldPassLabel);
                window.draw(oldPassBox);
                oldPassText.setString(string(oldPassInput.size(), '*'));
                window.draw(oldPassText);
                window.draw(newPassLabel);
                window.draw(newPassBox);
                newPassText.setString(string(newPassInput.size(), '*'));
                window.draw(newPassText);
                changePassBtn.draw(window);
                changePassBackBtn.draw(window);
                if (!changePassStatus.empty()) {
                    sf::Text status(font);
                    status.setString(changePassStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(220, 300));
                    window.draw(status);
                }
            }
            else if (dashboardScreen == DashboardScreen::NOTIFICATIONS) {
                // Only draw, do NOT check for clicks here!
                if (notifEntries.empty()) {
                    auto notifs = wallet.getNotifications();
                    float y = 100;
                    for (const auto& msg : notifs) {
                        sf::Text entry(font);
                        entry.setString(msg);
                        entry.setCharacterSize(18);
                        entry.setPosition(sf::Vector2f(60, y));
                        entry.setFillColor(sf::Color::Black);
                        notifEntries.push_back(entry);
                        y += 30;
                    }
                }
                window.draw(notifTitle);
                for (const auto& entry : notifEntries) window.draw(entry);
                notifBackBtn.draw(window);
            }
            else if (dashboardScreen == DashboardScreen::TOP_RECIPIENTS) {
                window.draw(topRecTitle);
                for (const auto& entry : topRecEntries) window.draw(entry);
                topRecBackBtn.draw(window);
            }
            else if (dashboardScreen == DashboardScreen::ADD_FRIEND) {
                window.draw(addFriendTitle);
                window.draw(addFriendLabel);
                window.draw(addFriendBox);
                addFriendText.setString(addFriendInput);
                window.draw(addFriendText);
                addFriendActionBtn.draw(window);
                addFriendBackBtn.draw(window);
                if (!addFriendStatus.empty()) {
                    sf::Text status(font);
                    status.setString(addFriendStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(300, 240));
                    window.draw(status);
                }
            }
            else if (dashboardScreen == DashboardScreen::REMOVE_FRIEND) {
                window.draw(removeFriendTitle);
                window.draw(removeFriendLabel);
                window.draw(removeFriendBox);
                removeFriendText.setString(removeFriendInput);
                window.draw(removeFriendText);
                removeFriendActionBtn.draw(window);
                removeFriendBackBtn.draw(window);
                if (!removeFriendStatus.empty()) {
                    sf::Text status(font);
                    status.setString(removeFriendStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(300, 240));
                    window.draw(status);
                }
            }
            else if (dashboardScreen == DashboardScreen::VIEW_FRIENDS) {
                window.draw(viewFriendsTitle);
                for (const auto& entry : friendsEntries) window.draw(entry);
                viewFriendsBackBtn.draw(window);
            }
            else if (dashboardScreen == DashboardScreen::BLOCK_USER) {
                window.draw(blockUserTitle);
                window.draw(blockUserLabel);
                window.draw(blockUserBox);
                blockUserText.setString(blockUserInput);
                window.draw(blockUserText);
                blockUserActionBtn.draw(window);
                blockUserBackBtn.draw(window);
                if (!blockUserStatus.empty()) {
                    sf::Text status(font);
                    status.setString(blockUserStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(300, 240));
                    window.draw(status);
                }
            }
            else if (dashboardScreen == DashboardScreen::UNBLOCK_USER) {
                window.draw(unblockUserTitle);
                window.draw(unblockUserLabel);
                window.draw(unblockUserBox);
                unblockUserText.setString(unblockUserInput);
                window.draw(unblockUserText);
                unblockUserActionBtn.draw(window);
                unblockUserBackBtn.draw(window);
                if (!unblockUserStatus.empty()) {
                    sf::Text status(font);
                    status.setString(unblockUserStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(300, 240));
                    window.draw(status);
                }
            }
            else if (dashboardScreen == DashboardScreen::CHECK_BLOCKED) {
                window.draw(checkBlockedTitle);
                window.draw(checkBlockedLabel);
                window.draw(checkBlockedBox);
                checkBlockedText.setString(checkBlockedInput);
                window.draw(checkBlockedText);
                checkBlockedActionBtn.draw(window);
                checkBlockedBackBtn.draw(window);
                if (!checkBlockedStatus.empty()) {
                    sf::Text status(font);
                    status.setString(checkBlockedStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(300, 240));
                    window.draw(status);
                }
            }
            else if (dashboardScreen == DashboardScreen::VIEW_USER_TRANS) {
                window.draw(viewUserTransTitle);
                window.draw(viewUserTransLabel);
                window.draw(viewUserTransBox);
                viewUserTransText.setString(viewUserTransInput);
                window.draw(viewUserTransText);
                viewUserTransActionBtn.draw(window);
                viewUserTransBackBtn.draw(window);
                if (!viewUserTransStatus.empty()) {
                    sf::Text status(font);
                    status.setString(viewUserTransStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(220, 360));
                    window.draw(status);
                }
                for (const auto& entry : userTransEntries) {
                    window.draw(entry);
                }
            }
            else if (dashboardScreen == DashboardScreen::ALL_USERS_BALANCES) {
                window.draw(allUsersBalancesTitle);
                for (const auto& entry : allUsersBalancesEntries) window.draw(entry);
                allUsersBalancesBackBtn.draw(window);
            }
            else if (dashboardScreen == DashboardScreen::CHECK_LOCKED) {
                window.draw(checkLockedTitle);
                window.draw(checkLockedLabel);
                window.draw(checkLockedBox);
                checkLockedText.setString(checkLockedInput);
                window.draw(checkLockedText);
                checkLockedActionBtn.draw(window);
                checkLockedBackBtn.draw(window);
                if (!checkLockedStatus.empty()) {
                    sf::Text status(font);
                    status.setString(checkLockedStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(300, 240));
                    window.draw(status);
                }
            }
            else if (dashboardScreen == DashboardScreen::SYS_BANK_BALANCE) {
                window.draw(sysBankBalanceTitle);
                sysBankBalanceValue.setString(to_string(wallet.getSystemBankBalance()));
                window.draw(sysBankBalanceValue);
                sysBankBalanceBackBtn.draw(window);
            }
            else if (dashboardScreen == DashboardScreen::LIST_USERS) {
                // Only draw UI elements below
                sf::Text title(font);
                title.setString("List Users");
                title.setCharacterSize(28);
                title.setPosition(sf::Vector2f(250, 40));
                title.setFillColor(sf::Color::Black);
                window.draw(title);

                vector<pair<string, double>> users;
                try {
                    users = wallet.getAllUsersWithBalances();
                } catch (...) {}

                float y = 100;
                if (!users.empty()) {
                    for (const auto& [uname, bal] : users) {
                        sf::Text entry(font);
                        entry.setString(uname + " | Balance: $" + to_string(bal));
                        entry.setCharacterSize(20);
                        entry.setPosition(sf::Vector2f(100, y));
                        entry.setFillColor(sf::Color::Black);
                        window.draw(entry);
                        y += 30;
                    }
                } else {
                    sf::Text status(font);
                    status.setString("No users found.");
                    status.setCharacterSize(20);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(100, y));
                    window.draw(status);
                }
                allUsersBalancesBackBtn.draw(window);
            }
            else if (dashboardScreen == DashboardScreen::SUSPEND_USER) {
                sf::Text title(font);
                title.setString("Suspend User");
                title.setCharacterSize(28);
                title.setPosition(sf::Vector2f(250, 40));
                title.setFillColor(sf::Color::Black);
                window.draw(title);
                // Username label and box
                sf::Text label(font);
                label.setString("Username:");
                label.setCharacterSize(22);
                label.setPosition(sf::Vector2f(100, 120));
                label.setFillColor(sf::Color::Black);
                window.draw(label);
                sf::RectangleShape box(sf::Vector2f(300, 40));
                box.setPosition(sf::Vector2f(300, 115));
                box.setFillColor(sf::Color(230, 230, 230));
                box.setOutlineColor(sf::Color::Black);
                box.setOutlineThickness(2);
                window.draw(box);
                sf::Text inputText(font);
                inputText.setString(suspendUserInput);
                inputText.setCharacterSize(22);
                inputText.setPosition(sf::Vector2f(310, 120));
                inputText.setFillColor(sf::Color::Black);
                window.draw(inputText);
                suspendUserActionBtn.draw(window);
                suspendUserBackBtn.draw(window);
                if (!suspendUserStatus.empty()) {
                    sf::Text status(font);
                    status.setString(suspendUserStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(300, 240));
                    window.draw(status);
                }
            }
            else if (dashboardScreen == DashboardScreen::ACTIVATE_USER) {
                sf::Text title(font);
                title.setString("Activate User");
                title.setCharacterSize(28);
                title.setPosition(sf::Vector2f(250, 40));
                title.setFillColor(sf::Color::Black);
                window.draw(title);
                // Username label and box
                sf::Text label(font);
                label.setString("Username:");
                label.setCharacterSize(22);
                label.setPosition(sf::Vector2f(100, 120));
                label.setFillColor(sf::Color::Black);
                window.draw(label);
                sf::RectangleShape box(sf::Vector2f(300, 40));
                box.setPosition(sf::Vector2f(300, 115));
                box.setFillColor(sf::Color(230, 230, 230));
                box.setOutlineColor(sf::Color::Black);
                box.setOutlineThickness(2);
                window.draw(box);
                sf::Text inputText(font);
                inputText.setString(activateUserInput);
                inputText.setCharacterSize(22);
                inputText.setPosition(sf::Vector2f(310, 120));
                inputText.setFillColor(sf::Color::Black);
                window.draw(inputText);
                activateUserActionBtn.draw(window);
                activateUserBackBtn.draw(window);
                if (!activateUserStatus.empty()) {
                    sf::Text status(font);
                    status.setString(activateUserStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(300, 240));
                    window.draw(status);
                }
            }
            else if (dashboardScreen == DashboardScreen::ADJUST_BALANCE) {
                sf::Text title(font);
                title.setString("Adjust Balance");
                title.setCharacterSize(28);
                title.setPosition(sf::Vector2f(250, 40));
                title.setFillColor(sf::Color::Black);
                window.draw(title);
                // Username label and box
                sf::Text userLabel(font);
                userLabel.setString("Username:");
                userLabel.setCharacterSize(22);
                userLabel.setPosition(sf::Vector2f(100, 120));
                userLabel.setFillColor(sf::Color::Black);
                window.draw(userLabel);
                sf::RectangleShape userBox(sf::Vector2f(300, 40));
                userBox.setPosition(sf::Vector2f(300, 115));
                userBox.setFillColor(sf::Color(230, 230, 230));
                userBox.setOutlineColor(sf::Color::Black);
                userBox.setOutlineThickness(2);
                window.draw(userBox);
                sf::Text userInputText(font);
                userInputText.setString(adjustUserInput);
                userInputText.setCharacterSize(22);
                userInputText.setPosition(sf::Vector2f(310, 120));
                userInputText.setFillColor(sf::Color::Black);
                window.draw(userInputText);
                // Amount label and box
                sf::Text amountLabel(font);
                amountLabel.setString("Amount:");
                amountLabel.setCharacterSize(22);
                amountLabel.setPosition(sf::Vector2f(100, 180));
                amountLabel.setFillColor(sf::Color::Black);
                window.draw(amountLabel);
                sf::RectangleShape amountBox(sf::Vector2f(300, 40));
                amountBox.setPosition(sf::Vector2f(300, 175));
                amountBox.setFillColor(sf::Color(230, 230, 230));
                amountBox.setOutlineColor(sf::Color::Black);
                amountBox.setOutlineThickness(2);
                window.draw(amountBox);
                sf::Text amountInputText(font);
                amountInputText.setString(adjustAmountInput);
                amountInputText.setCharacterSize(22);
                amountInputText.setPosition(sf::Vector2f(310, 180));
                amountInputText.setFillColor(sf::Color::Black);
                window.draw(amountInputText);
                adjustUserActionBtn.draw(window);
                adjustUserBackBtn.draw(window);
                if (!adjustUserStatus.empty()) {
                    sf::Text status(font);
                    status.setString(adjustUserStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(300, 240));
                    window.draw(status);
                }
            }
            else if (dashboardScreen == DashboardScreen::DELETE_USER) {
                sf::Text title(font);
                title.setString("Delete User");
                title.setCharacterSize(28);
                title.setPosition(sf::Vector2f(250, 40));
                title.setFillColor(sf::Color::Black);
                window.draw(title);
                // Username label and box
                sf::Text userLabel(font);
                userLabel.setString("Username:");
                userLabel.setCharacterSize(22);
                userLabel.setPosition(sf::Vector2f(100, 120));
                userLabel.setFillColor(sf::Color::Black);
                window.draw(userLabel);
                sf::RectangleShape userBox(sf::Vector2f(300, 40));
                userBox.setPosition(sf::Vector2f(300, 115));
                userBox.setFillColor(sf::Color(230, 230, 230));
                userBox.setOutlineColor(sf::Color::Black);
                userBox.setOutlineThickness(2);
                window.draw(userBox);
                sf::Text userInputText(font);
                userInputText.setString(deleteUserInput);
                userInputText.setCharacterSize(22);
                userInputText.setPosition(sf::Vector2f(310, 120));
                userInputText.setFillColor(sf::Color::Black);
                window.draw(userInputText);
                deleteUserActionBtn.draw(window);
                deleteUserBackBtn.draw(window);
                if (!deleteUserStatus.empty()) {
                    sf::Text status(font);
                    status.setString(deleteUserStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(300, 180));
                    window.draw(status);
                }
            }
            else if (dashboardScreen == DashboardScreen::UNLOCK_USER) {
                sf::Text title(font);
                title.setString("Unlock User");
                title.setCharacterSize(28);
                title.setPosition(sf::Vector2f(250, 40));
                title.setFillColor(sf::Color::Black);
                window.draw(title);
                allUsersBalancesBackBtn.draw(window);
            }
            else if (dashboardScreen == DashboardScreen::ADD_USER) {
                window.draw(addUserTitle);
                window.draw(addUserUsernameLabel);
                window.draw(addUserUsernameBox);
                addUserUsernameText.setString(addUserUsernameInput);
                window.draw(addUserUsernameText);
                window.draw(addUserPasswordLabel);
                window.draw(addUserPasswordBox);
                addUserPasswordText.setString(string(addUserPasswordInput.size(), '*'));
                window.draw(addUserPasswordText);
                addUserActionBtn.draw(window);
                addUserBackBtn.draw(window);
                if (!addUserStatus.empty()) {
                    sf::Text status(font);
                    status.setString(addUserStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(300, 300));
                    window.draw(status);
                }
            }
            else if (dashboardScreen == DashboardScreen::EDIT_USER) {
                window.draw(editUserTitle);
                window.draw(editUserOldUsernameLabel);
                window.draw(editUserOldUsernameBox);
                editUserOldUsernameText.setString(editUserOldUsernameInput);
                window.draw(editUserOldUsernameText);
                window.draw(editUserNewUsernameLabel);
                window.draw(editUserNewUsernameBox);
                editUserNewUsernameText.setString(editUserNewUsernameInput);
                window.draw(editUserNewUsernameText);
                window.draw(editUserNewPasswordLabel);
                window.draw(editUserNewPasswordBox);
                editUserNewPasswordText.setString(string(editUserNewPasswordInput.size(), '*'));
                window.draw(editUserNewPasswordText);
                editUserActionBtn.draw(window);
                editUserBackBtn.draw(window);
                if (!editUserStatus.empty()) {
                    sf::Text status(font);
                    status.setString(editUserStatus);
                    status.setCharacterSize(18);
                    status.setFillColor(sf::Color::Red);
                    status.setPosition(sf::Vector2f(300, 360));
                    window.draw(status);
                }
            }
        }

        window.display();
    }
    // Save data on exit
    wallet.saveToFile("wallet_data.dat");
    return 0;
}


