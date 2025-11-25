#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>

enum class TreeType {
    OAK,
    BIRCH,
    PINE,
    MAPLE,
    UNKNOWN
};

std::string treeTypeToString(TreeType type) {
    switch (type) {
    case TreeType::OAK: return "Oak (Deciduous)";
    case TreeType::BIRCH: return "Birch (Deciduous)";
    case TreeType::PINE: return "Pine (Coniferous)";
    case TreeType::MAPLE: return "Maple (Deciduous)";
    default: return "Unknown";
    }
}

class Tree {
private:
    static int total_trees_created_;
    int id_;
    std::string name_;

protected:
    TreeType type_;

public:
    Tree(const std::string& name, TreeType type)
        : name_(name), type_(type) {
        this->id_ = ++total_trees_created_;
    }

    virtual ~Tree() = default;

    virtual void wind() const = 0;

    int getID() const { return id_; }
    const std::string& getName() const { return name_; }
    TreeType getType() const { return type_; }

    static int getTotalTreesCreated() { return total_trees_created_; }
};

int Tree::total_trees_created_ = 0;

class Oak : public Tree {
private:
    static int oak_count_;
public:
    Oak(const std::string& name)
        : Tree(name, TreeType::OAK) {
        oak_count_++;
        std::cout << "[Oak] " << name << " created. ID: " << getID() << std::endl;
    }

    void wind() const override {
        std::cout << "-> Oak (" << getID() << "): Leaves rustle loudly in the wind." << std::endl;
    }

    static int getCount() { return oak_count_; }
};
int Oak::oak_count_ = 0;

class Birch : public Tree {
private:
    static int birch_count_;
public:
    Birch(const std::string& name)
        : Tree(name, TreeType::BIRCH) {
        birch_count_++;
        std::cout << "[Birch] " << name << " created. ID: " << getID() << std::endl;
    }

    void wind() const override {
        std::cout << "-> Birch (" << getID() << "): Thin branches sway elegantly in the breeze." << std::endl;
    }

    static int getCount() { return birch_count_; }
};
int Birch::birch_count_ = 0;

class Pine : public Tree {
private:
    static int pine_count_;
public:
    Pine(const std::string& name)
        : Tree(name, TreeType::PINE) {
        pine_count_++;
        std::cout << "[Pine] " << name << " created. ID: " << getID() << std::endl;
    }

    void wind() const override {
        std::cout << "-> Pine (" << getID() << "): Needles create a soft whistling sound." << std::endl;
    }

    static int getCount() { return pine_count_; }
};
int Pine::pine_count_ = 0;


class Forest {
protected:
    std::vector<std::unique_ptr<Tree>> trees_;
    std::string name_;

    virtual bool isCompatible(TreeType type) const = 0;

public:
    Forest(const std::string& name) : name_(name) {
        std::cout << "[Forest] Abstract Forest " << name << " established." << std::endl;
    }
    virtual ~Forest() = default;

    size_t getTreesNumber() const {
        return trees_.size();
    }

    void growUp(std::unique_ptr<Tree> tree) {
        if (!tree) return;

        if (isCompatible(tree->getType())) {
            std::cout << "[Forest " << name_ << "] Planting " << tree->getName() << "..." << std::endl;
            trees_.push_back(std::move(tree));
        }
        else {
            std::cout << "[Forest " << name_ << "] Error: Cannot plant " << tree->getName()
                << " (Type: " << treeTypeToString(tree->getType())
                << ") in this type of forest." << std::endl;
        }
    }

    void windAll() const {
        std::cout << "\n[Forest " << name_ << "] Strong winds sweep through the forest:" << std::endl;
        for (const auto& tree_ptr : trees_) {
            tree_ptr->wind();
        }
    }
};


class DeciduousForest : public Forest {
protected:
    bool isCompatible(TreeType type) const override {
        return (type == TreeType::OAK || type == TreeType::BIRCH || type == TreeType::MAPLE);
    }
public:
    DeciduousForest(const std::string& name) : Forest(name) {
        std::cout << "[DeciduousForest] " << name << " is ready for planting." << std::endl;
    }
};

class ConiferousForest : public Forest {
protected:
    bool isCompatible(TreeType type) const override {
        return (type == TreeType::PINE);
    }
public:
    ConiferousForest(const std::string& name) : Forest(name) {
        std::cout << "[ConiferousForest] " << name << " is ready for planting." << std::endl;
    }
};

int main() {
    
    std::cout << "        FOREST HIERARCHY AND POLYMORPHISM         " << std::endl;
    

    DeciduousForest leafy_woods("Greenwood");
    ConiferousForest needle_woods("Pinewood");

    auto oak1 = std::make_unique<Oak>("Mighty Oak");
    auto birch1 = std::make_unique<Birch>("White Birch");
    auto birch2 = std::make_unique<Birch>("Young Birch");
    auto pine1 = std::make_unique<Pine>("Tall Pine");
    auto pine2 = std::make_unique<Pine>("Old Pine");
    auto maple1 = std::make_unique<Oak>("Red Maple");

    std::cout << "\n--- Planting trees in DeciduousForest (Greenwood) ---" << std::endl;
    leafy_woods.growUp(std::move(oak1));
    leafy_woods.growUp(std::move(birch1));
    leafy_woods.growUp(std::move(birch2));
    leafy_woods.growUp(std::move(maple1));

    std::cout << "\n--- Planting trees in ConiferousForest (Pinewood) ---" << std::endl;
    needle_woods.growUp(std::move(pine1));
    needle_woods.growUp(std::move(pine2));

    auto oak2 = std::make_unique<Oak>("Failed Oak");
    needle_woods.growUp(std::move(oak2));

    leafy_woods.windAll();
    needle_woods.windAll();

    
    std::cout << "           COUNT OF EACH TREE TYPE             " << std::endl;
   
    std::cout << "Total Trees Ever Created: " << Tree::getTotalTreesCreated() << std::endl;
    std::cout << "--- Subclass Counts ---" << std::endl;
    std::cout << "Oak Count: " << Oak::getCount() << std::endl;
    std::cout << "Birch Count: " << Birch::getCount() << std::endl;
    std::cout << "Pine Count: " << Pine::getCount() << std::endl;

    std::cout << "\n[MAIN] Program ends. Memory managed by unique_ptr is automatically cleaned up." << std::endl;

    return 0;
}