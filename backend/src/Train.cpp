#include "Train.h"
#include "TimeUtils.h"
#include <sstream>
#include <iomanip>

Train::Train() 
    : trainNo(""), fromCityId(-1), toCityId(-1),
      departHour(0), departMinute(0), arriveHour(0), arriveMinute(0),
      price(0.0) {}

Train::Train(const std::string& trainNo, int fromCityId, int toCityId,
             int departHour, int departMinute, int arriveHour, int arriveMinute,
             double price)
    : trainNo(trainNo), fromCityId(fromCityId), toCityId(toCityId),
      departHour(departHour), departMinute(departMinute),
      arriveHour(arriveHour), arriveMinute(arriveMinute),
      price(price) {}

std::string Train::getTrainNo() const { return trainNo; }
int Train::getFromCityId() const { return fromCityId; }
int Train::getToCityId() const { return toCityId; }
int Train::getDepartHour() const { return departHour; }
int Train::getDepartMinute() const { return departMinute; }
int Train::getArriveHour() const { return arriveHour; }
int Train::getArriveMinute() const { return arriveMinute; }
double Train::getPrice() const { return price; }

std::string Train::getDepartTimeStr() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << departHour << ":"
        << std::setfill('0') << std::setw(2) << departMinute;
    return oss.str();
}

std::string Train::getArriveTimeStr() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << arriveHour << ":"
        << std::setfill('0') << std::setw(2) << arriveMinute;
    return oss.str();
}

int Train::getDepartTimeMinutes() const {
    return TimeUtils::toMinutes(departHour, departMinute);
}

int Train::getArriveTimeMinutes() const {
    return TimeUtils::toMinutes(arriveHour, arriveMinute);
}

int Train::getTravelTime() const {
    return TimeUtils::calculateTravelTime(getDepartTimeMinutes(), getArriveTimeMinutes());
}

std::string Train::serialize() const {
    std::ostringstream oss;
    oss << trainNo << "," << fromCityId << "," << toCityId << ","
        << departHour << "," << departMinute << ","
        << arriveHour << "," << arriveMinute << ","
        << std::fixed << std::setprecision(2) << price;
    return oss.str();
}

Train Train::deserialize(const std::string& data) {
    std::istringstream iss(data);
    std::string token;
    Train train;
    
    if (std::getline(iss, token, ',')) train.trainNo = token;
    if (std::getline(iss, token, ',')) train.fromCityId = std::stoi(token);
    if (std::getline(iss, token, ',')) train.toCityId = std::stoi(token);
    if (std::getline(iss, token, ',')) train.departHour = std::stoi(token);
    if (std::getline(iss, token, ',')) train.departMinute = std::stoi(token);
    if (std::getline(iss, token, ',')) train.arriveHour = std::stoi(token);
    if (std::getline(iss, token, ',')) train.arriveMinute = std::stoi(token);
    if (std::getline(iss, token, ',')) train.price = std::stod(token);
    
    return train;
}

std::ostream& operator<<(std::ostream& os, const Train& train) {
    os << train.trainNo << ": "
       << train.getDepartTimeStr() << " -> " << train.getArriveTimeStr()
       << " (￥" << std::fixed << std::setprecision(2) << train.price << ")";
    return os;
}

bool Train::operator==(const Train& other) const {
    return trainNo == other.trainNo;
}
