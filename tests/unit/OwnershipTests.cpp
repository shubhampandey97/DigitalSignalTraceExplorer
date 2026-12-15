
#include <gtest/gtest.h>

#include <memory>

namespace {

class LifetimeProbe final {
  public:
    explicit LifetimeProbe(bool& destroyed) noexcept : destroyed_(destroyed) {}

    ~LifetimeProbe() {
        destroyed_ = true;
    }

    LifetimeProbe(const LifetimeProbe&) = delete;
    LifetimeProbe& operator=(const LifetimeProbe&) = delete;

  private:
    bool& destroyed_;
};

} // namespace

TEST(OwnershipTests, UniquePtrOwnsObjectExclusively) {
    bool destroyed = false;

    {
        const auto object = std::make_unique<LifetimeProbe>(destroyed);

        ASSERT_NE(object, nullptr);
        EXPECT_FALSE(destroyed);
    }

    EXPECT_TRUE(destroyed);
}

TEST(OwnershipTests, UniquePtrCanTransferOwnership) {
    bool destroyed = false;

    auto firstOwner = std::make_unique<LifetimeProbe>(destroyed);
    auto secondOwner = std::move(firstOwner);

    EXPECT_EQ(firstOwner, nullptr);
    ASSERT_NE(secondOwner, nullptr);
    EXPECT_FALSE(destroyed);

    secondOwner.reset();

    EXPECT_TRUE(destroyed);
}

TEST(OwnershipTests, SharedPtrKeepsObjectAliveWhileOwnersExist) {
    bool destroyed = false;

    {
        auto firstOwner = std::make_shared<LifetimeProbe>(destroyed);
        const std::weak_ptr<LifetimeProbe> observer = firstOwner;

        EXPECT_EQ(firstOwner.use_count(), 1);
        EXPECT_FALSE(destroyed);

        {
            const auto secondOwner = observer.lock();

            ASSERT_TRUE(secondOwner);
            EXPECT_EQ(firstOwner.use_count(), 2);
            EXPECT_EQ(secondOwner.use_count(), 2);
            EXPECT_EQ(secondOwner.get(), firstOwner.get());
            EXPECT_FALSE(destroyed);
        }

        EXPECT_EQ(firstOwner.use_count(), 1);
        EXPECT_FALSE(destroyed);
    }

    EXPECT_TRUE(destroyed);
}

TEST(OwnershipTests, SharedPtrReleasesObjectAfterLastOwner) {
    bool destroyed = false;

    auto firstOwner = std::make_shared<LifetimeProbe>(destroyed);
    auto secondOwner = firstOwner;

    firstOwner.reset();

    EXPECT_FALSE(destroyed);

    secondOwner.reset();

    EXPECT_TRUE(destroyed);
}
