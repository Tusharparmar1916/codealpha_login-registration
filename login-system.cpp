#include <fstream>
#include <string>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <functional>

// Function to hash a password
std::string hashPassword(const std::string& password) {
    std::hash<std::string> hashFunction;
    return std::to_string(hashFunction(password));
}

// Function to register a new user
void registerUser() {
    std::string username, password, confirmPassword;
    std::cout << "Enter username: ";
    std::cin >> username;
    std::cout << "Enter password: ";
    std::cin >> password;
    std::cout << "Confirm password: ";
    std::cin >> confirmPassword;

    if (password != confirmPassword) {
        std::cout << "Passwords do not match. Registration failed." << std::endl;
        return;
    }

    // Check for duplicate usernames
    std::ifstream file(username + ".txt");
    if (file.is_open()) {
        std::cout << "Username already exists. Please choose a different username." << std::endl;
        file.close();
        return;
    }

    // Store user credentials securely
    std::ofstream userFile(username + ".txt");
    if (userFile.is_open()) {
        userFile << hashPassword(password);
        userFile.close();
        std::cout << "Registration successful." << std::endl;
    } else {
        std::cout << "Unable to create user file." << std::endl;
    }
}

// Function to login an existing user
void loginUser() {
    std::string username, password;
    std::cout << "Enter username: ";
    std::cin >> username;
    std::cout << "Enter password: ";
    std::cin >> password;

    // Check if username exists
    std::ifstream file(username + ".txt");
    if (!file.is_open()) {
        std::cout << "Username does not exist. Please register first." << std::endl;
        file.close();
        return;
    }

    // Verify user credentials
    std::string storedHash;
    std::getline(file, storedHash);
    file.close();
    if (storedHash == std::to_string(std::hash<std::string>{}(password))) {
        std::cout << "Login successful." << std::endl;
    } else {
        std::cout << "Incorrect password. Login failed." << std::endl;
    }
}

int main() {
    while (true) {
        std::cout << "1. Register" << std::endl;
        std::cout << "2. Login" << std::endl;
        std::cout << "3. Exit" << std::endl;
        int choice;
        std::cin >> choice;

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                return 0;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    }

    return 0;
}
