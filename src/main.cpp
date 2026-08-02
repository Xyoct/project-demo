
#include "../include/config.h"
#include "../include/log.h"
int main()
{
    Log& logger = Log::get();
    Config& config = Config::get();
    if (!config.init()) {
        logger.error("Init config fail!");
        return 1;
    }
    logger.info("Init config success!");
    return 0;
}
