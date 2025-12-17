#include <httplib.h>
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>

int main() {
    using namespace httplib;

    Server svr;

    // Endpoint to receive booking data
    svr.Post("/submit-booking", [](const Request& req, Response& res) {
        std::string bookingData = req.body;

        // Лог в консоль
        std::cout << "\n=== NEW BOOKING RECEIVED ===\n";
        std::cout << "Raw data: " << bookingData << std::endl;

        // Текущее время
        std::time_t now = std::time(nullptr);
        std::tm tm{};
#ifdef _WIN32
        localtime_s(&tm, &now);
#else
        localtime_r(&now, &tm);
#endif

        char timeBuffer[32];
        std::strftime(timeBuffer, sizeof(timeBuffer),
            "%Y-%m-%d %H:%M:%S", &tm);

        // Запись в файл
        std::ofstream file("Occasions.txt", std::ios::app);
        if (file.is_open()) {
            file << "[" << timeBuffer << "] "
                << bookingData << std::endl;
            file.close();
        }
        else {
            std::cerr << "Failed to open Occasions.txt\n";
        }

        // Ответ клиенту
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
