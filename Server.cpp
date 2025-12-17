#include <httplib.h>
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>

int main() {
#ifdef _WIN32
    HWND hwnd = GetConsoleWindow();
    if (hwnd) {
        ShowWindow(hwnd, SW_HIDE);
    }
#endif

    using namespace httplib;

    Server svr;

    // Endpoint to receive booking data
    svr.Post("/submit-booking", [](const Request& req, Response& res) {
        std::string bookingData = req.body;
        std::ofstream file("Occasions.txt", std::ios::app);
        if (file.is_open()) {
            file << bookingData << std::endl;
            file.close();
        }

        res.set_content("Booking data received successfully!",
            "text/plain");
        });

    // Health check
    svr.Get("/health", [](const Request&, Response& res) {
        res.set_content("Server is running", "text/plain");
        });

    svr.listen("0.0.0.0", 80);
    return 0;
}