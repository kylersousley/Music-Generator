#include "ApplicationData.h"
#include "product_aux.h"

int main() {
    ApplicationData app_data(std::cin, std::cout);
    return product(app_data);
}