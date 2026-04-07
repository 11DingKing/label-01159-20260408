#ifndef TRANSPORT_TYPE_H
#define TRANSPORT_TYPE_H

#include <string>

/**
 * 交通工具类型枚举
 */
enum class TransportType {
    TRAIN = 1,   // 火车
    FLIGHT = 2   // 飞机
};

/**
 * 交通工具类型工具类
 */
class TransportTypeUtils {
public:
    static std::string toString(TransportType type) {
        switch (type) {
            case TransportType::TRAIN: return "火车";
            case TransportType::FLIGHT: return "飞机";
            default: return "未知";
        }
    }
    
    static std::string toCode(TransportType type) {
        switch (type) {
            case TransportType::TRAIN: return "TRAIN";
            case TransportType::FLIGHT: return "FLIGHT";
            default: return "UNKNOWN";
        }
    }
    
    static TransportType fromInt(int value) {
        switch (value) {
            case 1: return TransportType::TRAIN;
            case 2: return TransportType::FLIGHT;
            default: return TransportType::TRAIN;
        }
    }
};

#endif // TRANSPORT_TYPE_H
