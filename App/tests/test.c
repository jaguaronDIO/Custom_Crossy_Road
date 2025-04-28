#include "test_array.h"
#include "test_create_print.h"
#include "test_generate.h"
#include "test_update.h"


int main(void) {
  test_array();
  test_create_print();
  test_generate();
  test_update();
  return 0;
}
