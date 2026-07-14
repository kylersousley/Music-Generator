#include "difference_aux.h"

int difference(ApplicationData& app_data) {
    double minuend = app_data.getDouble("Minuend? ");
    double subtrahend = app_data.getDouble("Subtrahend? ");
    double difference = minuend - subtrahend;
    app_data.getOutputStream() << "Difference " << difference << "\n";

    if (difference == 0) {
        return 0;
    } else if (difference < 0) {
        return 1;
    } else {
        return 2;
    }
}