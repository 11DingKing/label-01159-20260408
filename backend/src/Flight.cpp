#include "Flight.h"
#include "TimeUtils.h"
#include <sstream>
#include <iomanip>

Flight::Flight() 
    : flightNo(""), fromCityId(-1), toCityId(-1),
      departHour(0), departMinute(0), arriveHour(0), arriveMinute(0),
      price(0.0) {}

Flight::Flight(const std::string& flightNo, int fromCityId, int toCityId,
               int departHour, int departMinute, int arriveHour, int arriveMinute,
               double price)
    : flightNo(flightNo), fromCityId(fromCityId), toCityId(toCityId),
      departHour(departHour), departMinute(departMinute),
      arriveHour(arriveHour), arriveMinute(arriveMinute),
      price(price) {}

std::string Flight::getFlightNo() const { return flightNo; }
int Flight::getFromCityId() const { return fromCityId; }
int Flight::getToCityId() const { return toCityId; }
int Flight::getDepartHour() const { return departHour; }
int Flight::getDepartMinute() const { return departMinute; }
int Flight::getArriveHour() const { return arriveHour; }
int Flight::getArriveMinute() const { return arriveMinute; }
double Flight::getPrice() const { return price; }

std::string Flight::getDepartTimeStr() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << departHour << ":"
        << std::setfill('0') << std::setw(2) << departMinute;
    return oss.str();
}

std::string Flight::getArriveTimeStr() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << arriveHour << ":"
        << std::setfill('0') << std::setw(2) << arriveMinute;
    return oss.str();
}

int Flight::getDepartTimeMinutes() const {
    return TimeUtils::toMinutes(departHour, departMinute);
}

int Flight::getArriveTimeMinutes() const {
    return TimeUtils::toMinutes(arriveHour, arriveMinute);
}

int Flight::getFlightTime() const {
    return TimeUtils::calculateTravelTime(getDepartTimeMinutes(), getArriveTimeMinutes());
}

std::string Flight::serialize() const {
    std::ostringstream oss;
    oss << flightNo << "," << fromCityId << "," << toCityId << ","
        << departHour << "," << departMinute << ","
        << arriveHour << "," << arriveMinute << ","
        << std::fixed << std::setprecision(2) << price;
    return oss.str();
}

Flight Flight::deserialize(const std::string& data) {
    std::istringstream iss(data);
    std::string token;
    Flight flight;
    
    if (std::getline(iss, token, ',')) flight.flightNo = token;
    if (std::getline(iss, token, ',')) flight.fromCityId = std::stoi(token);
    if (std::getline(iss, token, ',')) flight.toCityId = std::stoi(token);
    if (std::getline(iss, token, ',')) flight.departHour = std::stoi(token);
    if (std::getline(iss, token, ',')) flight.departMinute = std::stoi(token);
    if (std::getline(iss, token, ',')) flight.arriveHour = std::stoi(token);
    if (std::getline(iss, token, ',')) flight.arriveMinute = std::stoi(token);
    if (std::getline(iss, token, ',')) flight.price = std::stod(token);
    
    return flight;
}

std::ostream& operator<<(std::ostream& os, const Flight& flight) {
    os << flight.flightNo << ": "
       << flight.getDepartTimeStr() << " -> " << flight.getArriveTimeStr()
       << " (￥" << std::fixed << std::setprecision(2) << flight.price << ")";
    return os;
}

bool Flight::operator==(const Flight& other) const {
    return flightNo == other.flightNo;
}
