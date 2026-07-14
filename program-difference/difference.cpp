#include "ApplicationData.h"
#include "difference_aux.h"

int main() {
    ApplicationData app_data(std::cin, std::cout);
    return difference(app_data);
}