#include "tool.h"

std::function<void(canvas&, int x, int y)> affectOnPix;

tool::tool(std::function<void(canvas&, int x, int y)> newAffect) {
    affectOnPix = newAffect;
}
