#include <vector>
#include <raylib.h>
#include "colors.h"
#include "grid.h"
using namespace std;

const Color green    = {76, 132, 122, 255};
const Color red      = {166, 91, 105, 255};
const Color orange   = {181, 125, 83, 255};
const Color yellow   = {190, 170, 105, 255};
const Color purple   = {126, 105, 153, 255};
const Color cyan     = {83, 145, 164, 255};
const Color blue     = {76, 105, 151, 255};

vector<Color> GetCellColors(){
    return { green, red, orange, yellow, purple, cyan, blue};
}
