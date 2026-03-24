#include "tool.h"

std::function<void(Canvas&, int x, int y)> affectOnPix;

tool::tool(std::function<void(Canvas&, int x, int y)> newAffect) {
    affectOnPix = newAffect;
}
