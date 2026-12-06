#pragma once
#include <vector>
#include <string>
#include <random>
#include <algorithm>
#include <map>

struct Word { 
    std::string name; 
    long long rarity; 
    std::string color_hex = "#ffffff"; 
};

struct Ingredient {
    std::string item_name;
    int count;
};

struct Gear {
    std::string name;
    double luck_bonus;
    double speed_bonus;
    std::string req_gear;
    std::vector<Ingredient> recipe;
    bool crafted = false;
};

    class SolsCore
    {
    private:
        std::vector<Word> pool;
        std::mt19937_64 rng{std::random_device{}()};
        std::map<std::string, int> inventory;

        int heavenly_potions = 0;
        int godlike_potions = 0;
        int heavenly_active_rolls = 0;
        int godlike_active_rolls = 0;
        int roll_count = 0;

        std::vector<Gear> right_gears;
        std::string equipped_right_gear = "None";

    double get_total_luck() {
        double gear_luck = 0.0;
        for (const auto& g : right_gears) {
            if (g.name == equipped_right_gear) {
                gear_luck = g.luck_bonus;
                break;
            }
        }

        double potion_bonus = 0.0;
        if (heavenly_active_rolls > 0) potion_bonus += 150000.0;
        if (godlike_active_rolls > 0) potion_bonus += 400000.0;

        double base = 1.0 + gear_luck + potion_bonus;
        if (roll_count % 10 == 0) return base * 2.0;
        return base;
    }

    public:
                SolsCore() {
            // --- TRANSCENDENT (1,000,000,000+) ---
            pool.push_back({"Tree_House", 3800000000LL, "#4dff88"});
            pool.push_back({"Equinox", 2500000000LL, "#f0f0ff"});
            pool.push_back({"Breakthrough", 1999999999LL, "#e6f2ff"});
            pool.push_back({"Luminosity", 1200000000LL, "#fff7b2"});
            pool.push_back({"Pixelation", 1073741824LL, "#ff55ff"});

            // --- GLORIOUS (100,000,000 - 999,999,999) ---
            pool.push_back({"Aegis", 825000000, "#4da6ff"});
            pool.push_back({"Sovereign", 750000000, "#ffd700"});
            pool.push_back({"Matrix_Overdrive", 503000000, "#ff2a2a"});
            pool.push_back({"Ruins", 500000000, "#66cc99"});
            pool.push_back({"Apostolos", 444000000, "#cc1111"});
            pool.push_back({"Gargantua", 430000000, "#ff6600"});
            pool.push_back({"Abyssal_Hunter", 400000000, "#0044cc"});
            pool.push_back({"Chillsear", 375000000, "#99e6ff"});
            pool.push_back({"Flora_Evergreen", 370073730, "#33cc66"});
            pool.push_back({"Atlas", 360000000, "#d4af37"});
            pool.push_back({"Orchestra", 336870912, "#ffe699"});
            pool.push_back({"Cytokinesis", 330400472, "#ff66b3"});
            pool.push_back({"Lotusfall", 320000000, "#ff99cc"});
            pool.push_back({"Perpetual", 315000000, "#80bfff"});
            pool.push_back({"Dreamer", 315000000, "#d9b3ff"});
            pool.push_back({"Maelstrom", 309999999, "#3385ff"});
            pool.push_back({"Bloodlust", 300000000, "#8b0000"});
            pool.push_back({"Overture_History", 300000000, "#50c878"});
            pool.push_back({"Exotic_Void", 299999999, "#cc33ff"});
            pool.push_back({"Prophecy", 275649430, "#ffd11a"});
            pool.push_back({"Astral_Zodiac", 267200000, "#9966ff"});
            pool.push_back({"Archangel", 250000000, "#ffe066"});
            pool.push_back({"Virtual_Memory", 232232232, "#00e6e6"});
            pool.push_back({"Hypervolt_Ever_Storm", 225000000, "#b366ff"});
            pool.push_back({"Lumenpool", 220000000, "#ffff99"});
            pool.push_back({"Impeached", 200000000, "#9933ff"});
            pool.push_back({"Felled", 180000000, "#cc3333"});
            pool.push_back({"Symphony", 175000000, "#80dfff"});
            pool.push_back({"Aichmalotos", 170000000, "#ff8080"});
            pool.push_back({"Overture", 150000000, "#3399ff"});
            pool.push_back({"Hammerhead", 120000000, "#4d94ff"});
            pool.push_back({"Lily", 112000000, "#ffb3d9"});
            pool.push_back({"Starscourge_Radiant", 100000000, "#ffaa80"});
            pool.push_back({"Spectraflow", 100000000, "#66ffcc"});
            pool.push_back({"Chromatic_Genesis", 99999999, "#e0b3ff"});

            // --- EXALTED & MYTHIC (1,000,000 - 99,999,999) ---
            pool.push_back({"Flying_Dutchman", 80000000, "#2eb872"});
            pool.push_back({"Twilight_Iridescent_Memory", 60000000, "#c299ff"});
            pool.push_back({"Matrix", 50000000, "#00ff44"});
            pool.push_back({"Exotic_Apex", 49999500, "#ff3366"});
            pool.push_back({"Overseer", 45000000, "#33cccc"});
            pool.push_back({"Ethereal", 35000000, "#b380ff"});
            pool.push_back({"Arcane_Dark", 30000000, "#6600cc"});
            pool.push_back({"Blizzard", 27315000, "#b3f0ff"});
            pool.push_back({"Chromatic", 20000000, "#ff66cc"});
            pool.push_back({"Arcane_Legacy", 15000000, "#99ccff"});
            pool.push_back({"Sirius", 14000000, "#ffd24d"});
            pool.push_back({"Hurricane", 13500000, "#66b3ff"});
            pool.push_back({"Sailor", 12000000, "#3385ff"});
            pool.push_back({"Starscourge", 10000000, "#ff4d4d"});
            pool.push_back({"Hyper_Volt", 7500000, "#b31aff"});
            pool.push_back({"Faith", 7250000, "#fff2cc"});
            pool.push_back({"Refraction", 7242000, "#b3f0ff"});
            pool.push_back({"Celestial_Divine", 7200000, "#ffffb3"});
            pool.push_back({"Anubis", 7200000, "#e6ac00"});
            pool.push_back({"Hades", 6666666, "#ff3300"});
            pool.push_back({"Twilight", 6000000, "#8c66ff"});
            pool.push_back({"Solar_Solstice", 5000000, "#ff9900"});
            pool.push_back({"Lunar_Full_Moon", 5000000, "#668cff"});
            pool.push_back({"Galaxy", 5000000, "#751aff"});
            pool.push_back({"Zeus", 4500000, "#ffff66"});
            pool.push_back({"Wraith", 4100000, "#666699"});
            pool.push_back({"Poseidon", 4000000, "#1a8cff"});
            pool.push_back({"Metabytes", 4000000, "#00ff99"});
            pool.push_back({"Aquatic_Flame", 4000000, "#ff751a"});
            pool.push_back({"Bejeweled", 3600000, "#ff66d9"});
            pool.push_back({"Alice", 3500000, "#99ccff"});
            pool.push_back({"Evanescent", 3360000, "#80d4ff"});
            pool.push_back({"Savior", 3200000, "#ffe066"});
            pool.push_back({"Apatite", 3133133, "#33cccc"});
            pool.push_back({"Orion", 3000000, "#6699ff"});
            pool.push_back({"Parasite", 3000000, "#99004d"});
            pool.push_back({"Virtual", 2500000, "#00e6e6"});
            pool.push_back({"Unbound", 2000000, "#800020"});
            pool.push_back({"Gravitational", 2000000, "#7300e6"});
            pool.push_back({"Buggify", 2000000, "#00cc44"});
            pool.push_back({"Respawn", 1999999, "#ff4d4d"});
            pool.push_back({"Archmage", 1766000, "#9933ff"});
            pool.push_back({"Obsidian", 1750000, "#4d3366"});
            pool.push_back({"Cosmos", 1520000, "#5c5cd6"});
            pool.push_back({"Astral", 1336000, "#8533ff"});
            pool.push_back({"Symbiosis", 1331201, "#66cc66"});
            pool.push_back({"Rage_Brawler", 1280000, "#ff3333"});
            pool.push_back({"Undefined", 1111111, "#808080"});
            pool.push_back({"Magnetic_Reverse_Polarity", 1024000, "#ff4dff"});
            pool.push_back({"Arcane", 1000000, "#66ccff"});
            pool.push_back({"Starlight_Kunzite", 1000000, "#ff99e6"});

            // --- LEGENDARY, UNIQUE & EPIC (10,000 - 999,999) ---
            pool.push_back({"Kyawthuite", 850000, "#cc66ff"});
            pool.push_back({"Warlock", 666000, "#9900cc"});
            pool.push_back({"Veylune", 550000, "#66b3ff"});
            pool.push_back({"Artifact", 500000, "#cc9900"});
            pool.push_back({"Hope", 488725, "#ffff80"});
            pool.push_back({"Terror", 400000, "#800000"});
            pool.push_back({"Vortex", 399999, "#3399ff"});
            pool.push_back({"Celestial", 350000, "#ffff99"});
            pool.push_back({"Lantern", 333333, "#ff9933"});
            pool.push_back({"Bounded", 200000, "#3366ff"});
            pool.push_back({"Aether", 180000, "#fff0b3"});
            pool.push_back({"Jazz", 160000, "#ffcc00"});
            pool.push_back({"Spectre", 140000, "#b3b3cc"});
            pool.push_back({"Jade", 125000, "#00cc66"});
            pool.push_back({"Comet", 120000, "#4dd2ff"});
            pool.push_back({"Undead_Devil", 120000, "#b30000"});
            pool.push_back({"Divinus_Angel", 120000, "#ffffcc"});
            pool.push_back({"Diaboli_Void", 100400, "#4d0099"});
            pool.push_back({"Exotic", 99999, "#ff3399"});
            pool.push_back({"Stormal", 90000, "#85a3e0"});
            pool.push_back({"Flow", 87000, "#66ffd9"});
            pool.push_back({"Permafrost", 73500, "#99ffff"});
            pool.push_back({"Nautilus", 70000, "#007399"});
            pool.push_back({"Hazard_Rays", 70000, "#99ff33"});
            pool.push_back({"Flushed_Lobotomy", 69000, "#ff99cc"});
            pool.push_back({"Lunar", 50000, "#6699ff"});
            pool.push_back({"Solar", 50000, "#ffaa00"});
            pool.push_back({"Starlight", 50000, "#fff2cc"});
            pool.push_back({"Star_Rider", 50000, "#ffd633"});
            pool.push_back({"Aquatic", 40000, "#1ab2ff"});
            pool.push_back({"Watt", 32768, "#ffff4d"});
            pool.push_back({"Copper", 29000, "#cc7a00"});
            pool.push_back({"Marsh", 25000, "#558000"});
            pool.push_back({"Crowned", 20000, "#ffdb4d"});
            pool.push_back({"Powered", 16384, "#ffff00"});
            pool.push_back({"Leak", 14000, "#33334d"});
            pool.push_back({"Rage_Heated", 12800, "#ff4d00"});
            pool.push_back({"Kawaii", 12300, "#ff99cc"});
            pool.push_back({"Undead", 12000, "#339933"});
            pool.push_back({"Corrosive", 12000, "#66cc00"});

            // --- RARE, UNCOMMON & COMMON (2 - 9,999) ---
            pool.push_back({"Atomic_Ribonucleic", 9876, "#33ff77"});
            pool.push_back({"Lost_Soul", 9200, "#99ccff"});
            pool.push_back({"Nihility", 9000, "#595959"});
            pool.push_back({"Honey", 8335, "#ffbf00"});
            pool.push_back({"Quartz", 8192, "#ffb3d9"});
            pool.push_back({"Doodle", 7500, "#ffffff"});
            pool.push_back({"Hazard", 7000, "#ccff33"});
            pool.push_back({"Flushed", 6900, "#ff80bf"});
            pool.push_back({"Targeted", 5000, "#ff1a1a"});
            pool.push_back({"Flutter", 5000, "#b3e6ff"});
            pool.push_back({"Hellfire", 4776, "#ff4d00"});
            pool.push_back({"Bleeding", 4444, "#cc0000"});
            pool.push_back({"Sidereum", 4096, "#9966ff"});
            pool.push_back({"Cola", 3999, "#994d00"});
            pool.push_back({"Flora", 3700, "#66ff66"});
            pool.push_back({"Player", 3000, "#66b3ff"});
            pool.push_back({"Glacier", 2304, "#99ebff"});
            pool.push_back({"ash", 2300, "#8c8c8c"});
            pool.push_back({"Magnetic", 2048, "#cc33ff"});
            pool.push_back({"Glock", 1700, "#a6a6a6"});
            pool.push_back({"Atomic", 1180, "#00ff80"});
            pool.push_back({"Hydrogen", 1111, "#80e5ff"});
            pool.push_back({"Precious", 1024, "#ffd11a"});
            pool.push_back({"Penumbra", 1010, "#4d4d80"});
            pool.push_back({"Umbra", 1010, "#333366"});
            pool.push_back({"Diaboli", 1004, "#cc0033"});
            pool.push_back({"Aquamarine", 900, "#33ffd6"});
            pool.push_back({"Wind", 900, "#b3ffd9"});
            pool.push_back({"Sapphire", 800, "#1a66ff"});
            pool.push_back({"Jackpot", 777, "#ffcc00"});
            pool.push_back({"Ink", 700, "#404040"});
            pool.push_back({"Gilded", 512, "#e6b800"});
            pool.push_back({"Emerald", 500, "#00cc44"});
            pool.push_back({"Forbidden", 403, "#990000"});
            pool.push_back({"Ruby", 350, "#ff1a40"});
            pool.push_back({"Topaz", 150, "#ffaa00"});
            pool.push_back({"Rage", 128, "#ff3300"});
            pool.push_back({"Dizzy", 123, "#cc99ff"});
            pool.push_back({"Crystallized", 64, "#80dfff"});
            pool.push_back({"Divinus", 32, "#ffff99"});
            pool.push_back({"Rare", 16, "#4da6ff"});
            pool.push_back({"Natural", 8, "#66cc66"});
            pool.push_back({"Good", 5, "#80ff80"});
            pool.push_back({"Uncommon", 4, "#bfbfbf"});
            pool.push_back({"Common", 2, "#e6e6e6"});
            std::sort(pool.begin(), pool.end(), [](const Word& a, const Word& b) {
            return a.rarity > b.rarity;
            });

            right_gears = {
                {"Luck_Glove", 0.25, 0.0, "", {{"Divinus", 2}, {"Crystallized", 1}, {"Rare", 3}}}, //
                {"Desire_Glove", 0.40, 0.0, "", {{"Rage", 1}, {"Diaboli", 1}, {"Ruby", 1}, {"Bleeding", 1}}}, //
                {"Lunar_Device", 0.0, 0.15, "", {{"Rare", 1}, {"Lunar", 1}, {"Divinus", 1}}}, //
                {"Solar_Device", 0.50, 0.0, "", {{"Solar", 1}, {"Divinus", 1}, {"Rare", 1}}}, //
                {"Frozen_Gauntlet", 1.50, -0.25, "", {{"Glacier", 1}, {"Permafrost", 1}}}, //
                {"Aqua_Device", 0.0, 0.10, "", {{"Aquamarine", 1}, {"Nautilus", 1}, {"Aquatic", 1}}}, //
                {"Shining_Star", 0.50, 0.0, "", {{"Star_Rider", 1}, {"Starlight", 1}}}, //
                {"Eclipse_Device", 0.50, 0.15, "Solar_Device", {{"Lunar", 1}}}, //
                {"Exo_Gauntlet", 1.00, 0.20, "", {{"Magnetic", 2}, {"Precious", 2}, {"Gilded", 3}, {"Sidereum", 1}, {"Exotic", 1}, {"Undead", 1}}}, //
                {"Windstorm_Device", 1.15, 0.25, "", {{"Wind", 25}, {"Stormal", 1}, {"Aquatic", 1}, {"Bounded", 1}}},
                {"Subzero_Device", 1.50, 0.30, "", {{"Permafrost", 2}, {"Crystallized", 600}, {"Aquatic", 2}, {"Glacier", 60}, {"Sidereum", 10}, {"Magnetic", 20}, {"Precious", 40}}}, //
                {"Galactic_Device", 2.50, 0.30, "Eclipse_Device", {{"Galaxy", 1}, {"Sapphire", 100}, {"Solar", 15}, {"Magnetic", 62}, {"Comet", 3}, {"Diaboli", 80}, {"Lunar", 15}}}, //
                {"Volcanic_Device", 2.90, 0.35, "Windstorm_Device", {{"Hades", 1}, {"Rage_Heated", 10}, {"Diaboli", 140}, {"Rage", 1000}}}, //
                {"Exoflex_Device", 3.40, 0.35, "Exo_Gauntlet", {{"Arcane", 3}, {"Jade", 5}, {"Exotic", 50}, {"Undead", 35}}}, //
                {"Hologrammer", 3.95, 0.35, "", {{"Virtual", 2}, {"Matrix", 1}, {"Powered", 250}, {"Watt", 80}}},
                {"Ragnaroker", 4.55, 0.40, "Volcanic_Device", {{"Hades", 3}, {"Rage_Heated", 45}, {"Solar_Solstice", 2}, {"Bleeding", 300}}}, //
                {"Starshaper", 7.00, 0.50, "Galactic_Device", {{"Starscourge", 1}, {"Sirius", 2}, {"Galaxy", 5}, {"Starlight", 150}, {"Comet", 30}}}, //
                {"Neuralyzer", 8.50, 0.70, "Hologrammer", {{"Hyper_Volt", 3}, {"Virtual", 15}, {"Watt", 800}, {"Powered", 1500}}}, //
                {"Genesis_Drive", 12.00, 1.00, "Neuralyzer", {{"Chromatic_Genesis", 1}, {"Matrix", 2}, {"Chromatic", 2}, {"Hyper_Volt", 10}, {"Virtual", 30}, {"Bounded", 200}, {"Aether", 200}, {"Exotic", 400}, {"Watt", 2400}, {"Powered", 4000}}}, //
                {"Heavenly_Device", 15.00, 1.20, "Genesis_Drive", {{"Archangel", 1}, {"Prophecy", 1}, {"Faith", 15}, {"Hope", 175}, {"Divinus_Angel", 500}}}, //
                {"Singularity_Gauntlet", 22.00, 2.00, "Heavenly_Device", {{"Orion", 100}, {"Starlight", 6000}, {"Powered", 12900}, {"Solar", 20000}, {"Lunar", 20000}}} //
            };
            }
        
            Word roll() 
        {
            roll_count ++;

            if (roll_count % 100 == 0) heavenly_potions++;
            if (roll_count % 1000 == 0) godlike_potions++;

            double luck = get_total_luck();
            for (const auto& word : pool) 
            {
                long long current_rarity = std::max(1LL, static_cast<long long>(word.rarity / luck));
                std::uniform_int_distribution<long long> dist(1, current_rarity);
                if (dist(rng) == 1) 
                {
                    inventory[word.name]++;
                    if (heavenly_active_rolls > 0) heavenly_active_rolls--;
                    if (godlike_active_rolls > 0) godlike_active_rolls--;
                    return word;
                }
            }
            inventory[pool.back().name]++;
            if (heavenly_active_rolls > 0) heavenly_active_rolls--;
            if (godlike_active_rolls > 0) godlike_active_rolls--;
            return pool.back();
        }

        std::string export_save_data() const {
        std::string out = std::to_string(roll_count) + " " + std::to_string(heavenly_potions) + " " + std::to_string(godlike_potions) + " " + std::to_string(heavenly_active_rolls) + " " + std::to_string(godlike_active_rolls) + "\n";
        for (const auto& item : inventory) {
            out += item.first + " " + std::to_string(item.second) + "\n";
        }

        out += "GEARS " + equipped_right_gear;
        for (const auto& g : right_gears) {
            if (g.crafted) out += " " + g.name;
        }
        out += "\n";

        return out;
    }

    void import_save_data(const std::string& data) {
        size_t pos = data.find('\n');
        if (pos == std::string::npos) return;
        
        std::string header = data.substr(0, pos);
        if (header.empty()) return;

        const char* ptr = header.c_str();
        char* end_ptr = nullptr;
        roll_count = static_cast<int>(std::strtoll(ptr, &end_ptr, 10));
        if (end_ptr != ptr && *end_ptr == ' ') {
            ptr = end_ptr + 1;
            heavenly_potions = static_cast<int>(std::strtoll(ptr, &end_ptr, 10));
            if (end_ptr != ptr && *end_ptr == ' ') {
                ptr = end_ptr + 1;
                godlike_potions = static_cast<int>(std::strtoll(ptr, &end_ptr, 10));
                if (end_ptr != ptr && *end_ptr == ' ') {
                    ptr = end_ptr + 1;
                    heavenly_active_rolls = static_cast<int>(std::strtoll(ptr, &end_ptr, 10));
                    if (end_ptr != ptr && *end_ptr == ' ') {
                        ptr = end_ptr + 1;
                        godlike_active_rolls = static_cast<int>(std::strtoll(ptr, &end_ptr, 10));
                    }
                }
            }
        }
        inventory.clear();
        
        size_t start = pos + 1;
        while (start < data.size()) {
            size_t end = data.find('\n', start);
            if (end == std::string::npos) break;
            
            std::string line = data.substr(start, end - start);
            if (line.rfind("GEARS ", 0) == 0) {
                std::string rest = line.substr(6);
                size_t p = 0;
                bool first = true;
                while (p < rest.size()) {
                    size_t sp = rest.find(' ', p);
                    std::string token = (sp == std::string::npos) ? rest.substr(p) : rest.substr(p, sp - p);
                    if (first) {
                        equipped_right_gear = token;
                        first = false;
                    } else {
                        for (auto& g : right_gears) {
                            if (g.name == token) g.crafted = true;
                        }
                    }
                    if (sp == std::string::npos) break;
                    p = sp + 1;
                }
                start = end + 1;
                continue;
            }

            size_t space = line.rfind(' ');
            if (space != std::string::npos && space > 0 && space + 1 < line.size()) {
                std::string word_name = line.substr(0, space);
                while (!word_name.empty() && word_name[0] == ' ') {
                    word_name.erase(0, 1);
                }
                int count = static_cast<int>(std::strtoll(line.c_str() + space + 1, nullptr, 10));
                if (!word_name.empty() && count > 0) {
                    inventory[word_name] += count;
                }
            }
            start = end + 1;
        }
    }

    int get_roll_count() const {return roll_count;}
   
    void reset_game() {
    inventory.clear();
    roll_count = 0;
    }

        std::string get_random_preview() {
        double luck = get_total_luck();
        for (const auto& word : pool) {
            long long current_rarity = std::max(1LL, static_cast<long long>(word.rarity / luck));
            std::uniform_int_distribution<long long> dist(1, current_rarity);
            if (dist(rng) == 1) {
                return word.name;
            }
        }
        return pool.back().name;
    }

    const std::map<std::string, int>& get_inventory() const {
    return inventory;
}

const std::vector<Word>& get_pool() const {
    return pool;
}

bool use_heavenly(int amount = 1) {
    if (heavenly_potions <= 0 || amount <= 0) return false;
    int to_use = std::min(heavenly_potions, amount);
    heavenly_potions -= to_use;
    heavenly_active_rolls += to_use;
    return true;
}

bool use_godlike(int amount = 1) {
    if (godlike_potions <= 0 || amount <= 0) return false;
    int to_use = std::min(godlike_potions, amount);
    godlike_potions -= to_use;
    godlike_active_rolls += to_use;
    return true;
}

int get_heavenly_count() const { return heavenly_potions; }
int get_godlike_count() const { return godlike_potions; }
int get_heavenly_active() const { return heavenly_active_rolls; }
int get_godlike_active() const { return godlike_active_rolls; }

std::string get_aura_color(const std::string& aura_name) const {
    for (const auto& w : pool) {
        if (w.name == aura_name) {
            if (w.color_hex != "#ffffff") return w.color_hex;
            if (w.rarity >= 100000000LL) return "#ff4dff"; // 100M+ (Global)
            if (w.rarity >= 10000000LL)  return "#ff3333"; // 10M+ (Mythic)
            if (w.rarity >= 1000000LL)   return "#ff66cc"; // 1M+ (Exalted)
            if (w.rarity >= 100000LL)    return "#aa66ff"; // 100k+
            if (w.rarity >= 10000LL)     return "#3399ff"; // 10k+
            if (w.rarity >= 1000LL)      return "#33cc66"; // 1k+
            return "#cccccc";                              // Обычные
        }
    }
    return "#ffffff";
}

std::string get_colored_inventory_bbcode() const {
    if (inventory.empty()) return "Инвентарь пуст";

    std::vector<Word> owned;
    for (const auto& w : pool) {
        if (inventory.count(w.name) && inventory.at(w.name) > 0) {
            owned.push_back(w);
        }
    }

    std::string out = "--- ИНВЕНТАРЬ ---\n";
    for (const auto& w : owned) {
        int count = inventory.at(w.name);
        std::string hex = get_aura_color(w.name);
        out += "[color=" + hex + "]" + w.name + "[/color] (1 / " + std::to_string(w.rarity) + ") x" + std::to_string(count) + "\n";
    }
    return out;
}

double get_roll_speed_multiplier() const {
    for (const auto& g : right_gears) {
        if (g.name == equipped_right_gear) {
            return std::max(0.2, 1.0 + g.speed_bonus);
        }
    }
    return 1.0;
}

bool can_craft_gear(const std::string& gear_name) const {
    for (const auto& g : right_gears) {
        if (g.name == gear_name) {
            if (g.crafted) return false;
            if (!g.req_gear.empty()) {
                bool has_req = false;
                for (const auto& prev : right_gears) {
                    if (prev.name == g.req_gear && prev.crafted) has_req = true;
                }
                if (!has_req) return false;
            }
            for (const auto& ing : g.recipe) {
                auto it = inventory.find(ing.item_name);
                if (it == inventory.end() || it->second < ing.count) return false;
            }
            return true;
        }
    }
    return false;
}

bool craft_or_equip_gear(const std::string& gear_name) {
    for (auto& g : right_gears) {
        if (g.name == gear_name) {
            if (g.crafted) {
                equipped_right_gear = g.name;
                return true;
            }
            if (!can_craft_gear(gear_name)) return false;
            for (const auto& ing : g.recipe) {
                inventory[ing.item_name] -= ing.count;
            }
            g.crafted = true;
            equipped_right_gear = g.name;
            return true;
        }
    }
    return false;
}

std::string get_equipped_gear() const { return equipped_right_gear; }

std::string get_gear_info(const std::string& gear_name) const {
    for (const auto& g : right_gears) {
        if (g.name == gear_name) {
            std::string status = (equipped_right_gear == g.name) ? "[НАДЕТО]" : (g.crafted ? "[СКРАФЧЕНО - НАДЕТЬ]" : "[КРАФТ]");
            std::string info = g.name + " " + status + "\n";
            info += "Удача: +" + std::to_string(static_cast<int>(g.luck_bonus * 100)) + "% | Скорость: +" + std::to_string(static_cast<int>(g.speed_bonus * 100)) + "%\nРецепт: ";
            if (!g.req_gear.empty()) info += g.req_gear + " + ";
            for (size_t i = 0; i < g.recipe.size(); ++i) {
                int have = inventory.count(g.recipe[i].item_name) ? inventory.at(g.recipe[i].item_name) : 0;
                info += g.recipe[i].item_name + " (" + std::to_string(have) + "/" + std::to_string(g.recipe[i].count) + ")";
                if (i + 1 < g.recipe.size()) info += "\n ";
            }
            return info;
        }
    }
    return "";
}

std::vector<std::string> get_all_gear_names() const {
    std::vector<std::string> names;
    for (const auto& g : right_gears) names.push_back(g.name);
    return names;
}
};
