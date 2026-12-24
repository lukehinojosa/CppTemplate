#include <doctest/doctest.h>

#include <string>
#include <vector>

#include <core/Assert.h>
#include <engine/Math.h>
#include <objects/Light.h>
#include <objects/Shape.h>
#include <objects/World.h>

using core::Data;
using engine::Vector3;
using objects::GameObject;
using objects::World;

namespace
{
    constexpr const char* POST = "prefab_tests/post.prefab";
    constexpr const char* FENCE = "prefab_tests/fence.prefab";

    // Points at something, as a script of a game's would
    class Pointer : public objects::Component
    {
    public:
        static constexpr const char* TYPE = "Pointer";

        objects::Reference<GameObject> target;
        objects::Reference<objects::Light> lamp;

        void visit(objects::Properties& values) override
        {
            values("target", target);
            values("lamp", lamp);
        }
    };
    const objects::AddComponent<Pointer> POINTER;

    // Files that are only in the engine's own list, so nothing is left on the drive
    struct Files
    {
        Files() = default;
        ~Files() { clear(); }
        Files(const Files&) = delete;
        Files& operator=(const Files&) = delete;

        static void clear()
        {
            objects::setOpenScene(POST, {});
            objects::setOpenScene(FENCE, {});
        }
    };

    // A pole with a lamp on top, which it points at
    GameObject& makePost(World& world)
    {
        GameObject& post = world.add("Post");
        post.setPosition({ 5.0f, 0.0f, 0.0f });
        GameObject& pole = world.add("Pole", &post);
        pole.add<objects::Shape>();
        GameObject& lamp = world.add("Lamp", &post);
        lamp.setPosition({ 0.0f, 2.0f, 0.0f });
        lamp.add<objects::Light>().intensity = 3.0f;
        Pointer& pointer = post.add<Pointer>();
        pointer.target = pole;
        pointer.lamp = *lamp.get<objects::Light>();
        return post;
    }

    void keepPost()
    {
        World world;
        objects::setOpenScene(POST, world.makePrefab(makePost(world)));
    }

    GameObject& addPost(World& world, GameObject* pParent = nullptr)
    {
        GameObject* pPost = world.addPrefab(POST, pParent);
        REQUIRE(pPost != nullptr);
        return *pPost;
    }

    GameObject& get(const World& world, const std::string& path)
    {
        GameObject* pObject = world.find(path);
        REQUIRE_MESSAGE(pObject != nullptr, path);
        return *pObject;
    }

    std::string describeAll(const World& world)
    {
        std::string text;
        for (GameObject* pObject : world.list())
        {
            text += World::describe(*pObject).write(true) + "\n";
        }
        return text;
    }

    // Saved and read again, which has to be the same in every way
    void checkComesBack(World& world)
    {
        const std::string before = describeAll(world);
        const Data saved = world.save();
        World other;
        REQUIRE(other.load(saved).isOk());
        CHECK(describeAll(other) == before);
        CHECK(other.save().write(true) == saved.write(true));
    }
}

TEST_CASE("an instance of a prefab has all of it, and points at its own parts")
{
    const Files files;
    keepPost();
    World world;
    GameObject& one = addPost(world);
    GameObject& two = addPost(world);
    CHECK(one.getChildren().size() == 2);
    CHECK(one.getPosition().x == 0.0f); // Where it was made doesn't matter
    for (GameObject* pPost : { &one, &two })
    {
        const Pointer* pPointer = pPost->get<Pointer>();
        REQUIRE(pPointer != nullptr);
        CHECK(pPointer->target.get(world) == pPost->getChildren()[0]);
        CHECK(pPointer->lamp.get(world) == pPost->getChildren()[1]->get<objects::Light>());
    }
    CHECK(one.getChildren()[0]->getId() != two.getChildren()[0]->getId());
    CHECK(world.findInstance(*one.getChildren()[1]) == &one);
    CHECK(world.addPrefab("prefab_tests/none.prefab") == nullptr);
    CHECK(world.getCount() == 6);
}

TEST_CASE("a scene only keeps what was changed in an instance")
{
    const Files files;
    keepPost();
    World world;
    GameObject& post = addPost(world);
    post.setPosition({ 1.0f, 2.0f, 3.0f });
    Data saved = world.save();
    REQUIRE(saved.get("objects").getCount() == 1);
    CHECK_FALSE(saved.get("objects").at(0).has("changes"));
    checkComesBack(world);

    GameObject& lamp = *post.getChildren()[1];
    lamp.get<objects::Light>()->intensity = 9.0f;
    lamp.setName("Bright");
    world.add("Bird", &lamp);
    world.remove(*post.getChildren()[0]);
    saved = world.save();
    CHECK(saved.get("objects").getCount() == 2);
    CHECK(saved.get("objects").at(0).get("changes").getCount() == 1);
    CHECK(saved.get("objects").at(0).get("removed").getCount() == 1);
    checkComesBack(world);
}

TEST_CASE("components and an order that were changed in an instance come back")
{
    const Files files;
    keepPost();
    World world;
    GameObject& post = addPost(world);
    GameObject& lamp = *post.getChildren()[1];
    lamp.remove(*lamp.get<objects::Light>());
    lamp.add<objects::Shape>();
    lamp.add<Pointer>().target = post;
    GameObject& first = world.add("First", &post);
    REQUIRE(world.move(first, &post, World::Keep::OWN_PLACE, 0));
    REQUIRE(world.move(lamp, &post, World::Keep::OWN_PLACE, 1));
    checkComesBack(world);
    CHECK(world.findInstance(first) == nullptr);
    CHECK(world.findInstance(lamp) == &post);
}

TEST_CASE("a change to a prefab is in every instance, but for what each has changed")
{
    const Files files;
    keepPost();
    World world;
    const objects::Id one = addPost(world).getId();
    const objects::Id two = addPost(world).getId();
    const auto getLamp = [&world](objects::Id id) -> objects::Light& { return *world.find(id)->as<GameObject>()->getChildren()[1]->get<objects::Light>(); };
    getLamp(two).intensity = 8.0f;

    World prefab;
    REQUIRE(prefab.loadFile(POST).isOk());
    get(prefab, "Post/Lamp").get<objects::Light>()->intensity = 5.0f;
    get(prefab, "Post/Lamp").setPosition({ 0.0f, 4.0f, 0.0f });
    prefab.add("Sign", prefab.getRoots().front());
    objects::setOpenScene(POST, prefab.save());
    world.reloadPrefabs();
    CHECK(getLamp(one).intensity == 5.0f);
    CHECK(getLamp(two).intensity == 8.0f);
    CHECK(getLamp(two).getObject().getPosition().y == 4.0f);
    CHECK(world.findAll("Post/Sign").size() == 2);
    checkComesBack(world);
}

TEST_CASE("prefabs can have prefabs inside them")
{
    const Files files;
    keepPost();
    World maker;
    GameObject& made = maker.add("Fence");
    addPost(maker, &made).setPosition({ -1.0f, 0.0f, 0.0f });
    GameObject& second = addPost(maker, &made);
    second.setPosition({ 1.0f, 0.0f, 0.0f });
    second.getChildren()[1]->get<objects::Light>()->intensity = 7.0f;
    const Data file = maker.makePrefab(made);
    CHECK(file.get("objects").getCount() == 3); // The posts only say what's different about them
    objects::setOpenScene(FENCE, file);

    World world;
    GameObject* pFence = world.addPrefab(FENCE);
    REQUIRE(pFence != nullptr);
    CHECK(world.getCount() == 7);
    CHECK(world.listPrefabs().size() == 2);
    GameObject& post = *pFence->getChildren()[1];
    CHECK(world.findInstance(*post.getChildren()[1]) == pFence);
    CHECK(post.getChildren()[1]->get<objects::Light>()->intensity == 7.0f);
    CHECK(post.get<Pointer>()->target.get(world) == post.getChildren()[0]);
    CHECK(world.save().get("objects").getCount() == 1);
    post.getChildren()[1]->get<objects::Light>()->intensity = 2.0f;
    checkComesBack(world);

    // A change to the inner one gets there as well
    World prefab;
    REQUIRE(prefab.loadFile(POST).isOk());
    get(prefab, "Post/Pole").setName("Pillar");
    objects::setOpenScene(POST, prefab.save());
    world.reloadPrefabs();
    CHECK(world.findAll("Fence/Post/Pillar").size() == 2);

    // Taken apart, what was inside is an instance of its own again
    world.unlinkPrefab(*world.getRoots().front());
    CHECK(world.getRoots().front()->getPrefab().empty());
    CHECK(world.getRoots().front()->getChildren()[0]->getPrefab() == POST);
    checkComesBack(world);
}

TEST_CASE("a prefab with itself inside it doesn't go on forever")
{
    const Files files;
    keepPost();
    World world;
    GameObject& post = addPost(world);
    addPost(world, post.getChildren()[0]);
    objects::setOpenScene(POST, world.makePrefab(post));
    World other;
    GameObject* pPost = other.addPrefab(POST);
    REQUIRE(pPost != nullptr);
    CHECK(other.getCount() < 10);
}

TEST_CASE("an object becomes an instance of what's made from it, and stays as it was")
{
    const Files files;
    World world;
    GameObject& outside = world.add("Outside");
    GameObject& post = makePost(world);
    GameObject& lamp = get(world, "Post/Lamp");
    lamp.add<Pointer>().target = outside;
    const std::string before = describeAll(world);
    const Data file = world.makePrefab(post);
    CHECK(file.write(false).find(objects::writeId(outside.getId())) == std::string::npos); // A file can't point at a scene
    objects::setOpenScene(POST, file);
    world.linkPrefab(post, POST);
    CHECK(world.findInstance(lamp) == &post);
    CHECK(world.save().get("objects").getCount() == 2);
    checkComesBack(world);
    world.unlinkPrefab(post);
    CHECK(describeAll(world) == before);
}

TEST_CASE("what was changed in an instance can be put in its prefab, or taken back")
{
    const Files files;
    keepPost();
    World world;
    GameObject& post = addPost(world);
    post.setPosition({ 9.0f, 0.0f, 0.0f });
    post.getChildren()[1]->get<objects::Light>()->intensity = 6.0f;
    world.add("Sign", &post).add<objects::Shape>();
    const Data original = world.findOriginal(*post.getChildren()[1]);
    CHECK(original.get("components").at(0).get("values").get("intensity").getNumber() == 3.0);
    CHECK(world.findOriginal(*post.getChildren()[2]).isNothing());

    objects::setOpenScene(POST, world.makePrefab(post));
    world.linkPrefab(post, POST);
    CHECK_FALSE(world.save().get("objects").at(0).has("changes"));
    GameObject& other = addPost(world);
    CHECK(other.getPosition().x == 0.0f);
    CHECK(other.getChildren().size() == 3);
    CHECK(other.getChildren()[1]->get<objects::Light>()->intensity == 6.0f);

    // What each is called is its own, as where it is
    CHECK_FALSE(world.isChanged(other));
    other.setName("Other");
    other.setPosition({ 0.0f, 0.0f, 4.0f });
    CHECK_FALSE(world.isChanged(other));
    CHECK(world.makePrefab(other).get("objects").at(0).get("name").getText() == "Post");
    other.getChildren()[0]->setName("Pillar");
    CHECK(world.isChanged(other));
    other.getChildren()[1]->get<objects::Light>()->intensity = 1.0f;
    world.remove(*other.getChildren()[0]);
    world.add("Extra", &other);
    const objects::Id id = other.getId();
    GameObject* pReset = world.resetPrefab(other);
    REQUIRE(pReset != nullptr);
    CHECK(pReset->getId() == id);
    CHECK(world.findPlace(*pReset) == 1);
    CHECK(pReset->getPosition().z == 4.0f);
    CHECK(pReset->getName() == "Other");
    CHECK_FALSE(world.isChanged(*pReset));
    CHECK(pReset->getChildren().size() == 3);
    CHECK(pReset->getChildren()[1]->get<objects::Light>()->intensity == 6.0f);
}

TEST_CASE("copies of an instance, and of only part of one")
{
    const Files files;
    keepPost();
    World world;
    GameObject& post = addPost(world);
    post.getChildren()[1]->get<objects::Light>()->intensity = 6.0f;
    world.add("Extra", &post);
    GameObject& copy = world.copy(post);
    CHECK(copy.getPrefab() == POST);
    CHECK(copy.getChildren().size() == 3);
    CHECK(world.findInstance(*copy.getChildren()[1]) == &copy);
    CHECK(copy.get<Pointer>()->target.get(world) == copy.getChildren()[0]);
    CHECK(world.save().get("objects").getCount() == 4);
    checkComesBack(world);

    GameObject& lamp = world.copy(*post.getChildren()[1]);
    CHECK(lamp.getParent() == &post);
    CHECK(world.findInstance(lamp) == nullptr);
    checkComesBack(world);
}

TEST_CASE("nothing is lost while a prefab is missing")
{
    const Files files;
    keepPost();
    World file;
    REQUIRE(file.loadFile(POST).isOk());
    const Data post = file.save();
    World world;
    GameObject& changed = addPost(world);
    changed.setPosition({ 2.0f, 0.0f, 0.0f });
    changed.getChildren()[1]->get<objects::Light>()->intensity = 6.0f;
    world.add("Bird", changed.getChildren()[1]);
    world.add("After");
    const std::string before = describeAll(world);

    SUBCASE("when the scene is opened")
    {
        const Data saved = world.save();
        Files::clear();
        REQUIRE(world.load(saved).isOk());
        REQUIRE(world.getRoots().size() == 2);
        CHECK(world.getRoots()[0]->isPrefabMissing());
        CHECK(world.getRoots()[0]->getPosition().x == 2.0f);
        const Data again = world.save();
        GameObject& copy = world.copy(*world.getRoots()[0]);
        CHECK(copy.isPrefabMissing());
        objects::setOpenScene(POST, post);
        world.reloadPrefabs();
        REQUIRE(world.getRoots().size() == 3);
        for (const GameObject* pEach : { world.getRoots()[0], world.getRoots()[1] })
        {
            REQUIRE(pEach->getChildren().size() == 2);
            CHECK(pEach->getChildren()[1]->get<objects::Light>()->intensity == 6.0f);
            CHECK(pEach->getChildren()[1]->getChildren().size() == 1);
        }
        REQUIRE(world.load(again).isOk());
        CHECK(describeAll(world) == before);
    }
    SUBCASE("when it goes while the scene is open")
    {
        Files::clear();
        world.readPrefabsAgain();
        const Data saved = world.save();
        CHECK(world.load(saved).isOk());
        CHECK(describeAll(world) == before);
        objects::setOpenScene(POST, post);
        world.reloadPrefabs();
        CHECK(describeAll(world) == before);
        CHECK(world.save().get("objects").getCount() == 3);
    }
}
