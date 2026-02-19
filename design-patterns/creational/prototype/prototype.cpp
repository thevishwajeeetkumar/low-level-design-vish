The Prototype Design Pattern is a creational design pattern that lets you create new objects by cloning existing ones, instead of instantiating them from scratch.
This can be particularly useful when the process of creating an object is expensive or complex, and you want to avoid the overhead of creating a new instance from scratch.
The Prototype pattern specifies the kinds of objects to create using a prototypical instance and creates new objects by copying (cloning) this prototype.

1. Prototype Interface: This is an interface that declares a method for cloning itself.

    class EnemyPrototype
{
public:
    virtual EnemyPrototype *clone() const = 0;
    virtual ~EnemyPrototype() {}
}

2. Concrete Prototypes : These are classes that implement the Prototype interface and represent specific types of objects that can be cloned.

                         class Enemy : public EnemyPrototype
{
private:
    string type;
    int health;
    double speed;
    bool armored;
    string weapon;

public:
    Enemy(string type, int health, double speed, bool armored, string weapon)
        : type(type), health(health), speed(speed), armored(armored), weapon(weapon) {}

    Enemy *clone() override
    {
        return new Enemy(type, health, speed, armored, weapon);
    }

    void setHealth(int health)
    {
        this->health = health;
    }

    void printStats()
    {
        cout << type << " [Health: " << health
             << ", Speed: " << speed
             << ", Armored: " << (armored ? "true" : "false")
             << ", Weapon: " << weapon << "]" << endl;
    }
}

    3.(Optional) : Create a Prototype Registry(EnemyRegistry) : This is a class that maintains a registry of prototype instances.It allows clients to register prototypes
    and retrieve clones of them.

        class EnemyRegistry
{
private:
    map<string, Enemy *> prototypes;

public:
    void registerPrototype(string key, Enemy *prototype)
    {
        prototypes[key] = prototype;
    }

    Enemy *get(string key)
    {
        auto it = prototypes.find(key);
        if (it != prototypes.end())
        {
            return it->second->clone();
        }
        throw invalid_argument("No prototype registered for: " + key);
    }

    ~EnemyRegistry()
    {
        for (auto &pair : prototypes)
        {
            delete pair.second;
        }
    }
};

4 Step 4 : Using the Registry in Your Game int main()
{
    EnemyRegistry registry;

    // Register prototype enemies
    registry.registerPrototype("flying", new Enemy("FlyingEnemy", 100, 12.0, false, "Laser"));
    registry.registerPrototype("armored", new Enemy("ArmoredEnemy", 300, 6.0, true, "Cannon"));

    // Clone from registry
    Enemy *e1 = registry.get("flying");
    Enemy *e2 = registry.get("flying");
    e2->setHealth(80); // maybe this one was spawned with less HP

    Enemy *e3 = registry.get("armored");

    // Print stats to verify
    e1->printStats();
    e2->printStats();
    e3->printStats();
    // Clean up
    delete e1;
    delete e2;
    delete e3;
    return 0;
}