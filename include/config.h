#pragma once
class Config {
   public:
    Config(const Config&) = delete;
    Config& operator=(const Config&) = delete;
    static Config& get(); 
    bool init();
    bool inited = false;

   private:
    Config()= default;
    ~Config()= default;
};
