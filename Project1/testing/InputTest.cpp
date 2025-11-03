#include "gtest/gtest.h"
#include "../src/Input.h"
#include <vector>
#include <algorithm>

class InputTest : public ::testing::Test {
public:
    void SetUp() override {
        // code here will execute just before the test ensues 
        voting = nullptr;
        candidates =  nullptr;
        ballots = nullptr;
    }
}