#include "City.h"
#include <sstream>

City::City() : id(-1), name("") {}

City::City(int id, const std::string& name) : id(id), name(name) {}

int City::getId() const {
    return id;
}

std::string City::getName() const {
    return name;
}

void City::setId(int id) {
    this->id = id;
}

void City::setName(const std::string& name) {
    this->name = name;
}

std::string City::serialize() const {
    std::ostringstream oss;
    oss << id << "," << name;
    return oss.str();
}

City City::deserialize(const std::string& data) {
    std::istringstream iss(data);
    std::string token;
    
    City city;
    
    if (std::getline(iss, token, ',')) {
        city.id = std::stoi(token);
    }
    if (std::getline(iss, token, ',')) {
        city.name = token;
    }
    
    return city;
}

std::ostream& operator<<(std::ostream& os, const City& city) {
    os << "[" << city.id << "] " << city.name;
    return os;
}

bool City::operator==(const City& other) const {
    return id == other.id && name == other.name;
}
