#include "product_aux.h"

int product(ApplicationData& app_data) {
    double factor_1 = app_data.getDouble("Factor 1? ");
    double factor_2 = app_data.getDouble("Factor 2? ");
    double product = factor_1 * factor_2;
    app_data.getOutputStream() << "Product: " << product << "\n";
    if (product == 0) {
        return 0;
    } else if (product < 0) {
        return 1;
    } else {
        return 2;
    }
}