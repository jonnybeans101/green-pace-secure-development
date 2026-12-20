// Uncomment the next line to use precompiled headers
#include "pch.h"
// Uncomment the next line if you do not use precompiled headers
//#include "gtest/gtest.h"

#include <cassert>
#include <cstdlib>
#include <ctime>
#include <memory>
#include <stdexcept>
#include <vector>

// The global test environment setup and tear down.
class Environment : public ::testing::Environment
{
public:
    ~Environment() override = default;

    void SetUp() override
    {
        // Initialize the random seed used by add_entries().
        srand(static_cast<unsigned int>(time(nullptr)));
    }

    void TearDown() override {}
};

// Test fixture that creates a fresh vector for every unit test.
class CollectionTest : public ::testing::Test
{
protected:
    std::unique_ptr<std::vector<int>> collection;

    void SetUp() override
    {
        collection.reset(new std::vector<int>);
    }

    void TearDown() override
    {
        collection->clear();
        collection.reset(nullptr);
    }

    // Add random integer values from 0 through 99 to the collection.
    void add_entries(int count)
    {
        assert(count > 0);
        for (auto i = 0; i < count; ++i)
        {
            collection->push_back(rand() % 100);
        }
    }
};

// Starter test: verify the smart pointer owns a valid vector.
TEST_F(CollectionTest, CollectionSmartPointerIsNotNull)
{
    ASSERT_TRUE(collection);
    ASSERT_NE(collection.get(), nullptr);
}

// Starter test: verify a newly created vector is empty.
TEST_F(CollectionTest, IsEmptyOnCreate)
{
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0u);
}

/*
 * The starter AlwaysFail test is intentionally disabled because it is only
 * provided to demonstrate a failure in Test Explorer. Leaving it active would
 * make an otherwise correct submission report a failed test.
 *
TEST_F(CollectionTest, AlwaysFail)
{
    FAIL();
}
*/

// 1. Verify adding one value to an empty collection.
TEST_F(CollectionTest, CanAddToEmptyVector)
{
    ASSERT_TRUE(collection->empty());
    ASSERT_EQ(collection->size(), 0u);

    add_entries(1);

    EXPECT_FALSE(collection->empty());
    EXPECT_EQ(collection->size(), 1u);
}

// 2. Verify adding five values increases the size to five.
TEST_F(CollectionTest, CanAddFiveValuesToVector)
{
    ASSERT_TRUE(collection->empty());

    add_entries(5);

    EXPECT_FALSE(collection->empty());
    EXPECT_EQ(collection->size(), 5u);
}

// 3. max_size() must always be at least as large as size().
TEST_F(CollectionTest, MaxSizeIsGreaterThanOrEqualToSize)
{
    EXPECT_GE(collection->max_size(), collection->size());

    add_entries(1);
    EXPECT_GE(collection->max_size(), collection->size());

    add_entries(4); // total = 5
    EXPECT_GE(collection->max_size(), collection->size());

    add_entries(5); // total = 10
    EXPECT_GE(collection->max_size(), collection->size());
}

// 4. capacity() must always be at least as large as size().
TEST_F(CollectionTest, CapacityIsGreaterThanOrEqualToSize)
{
    EXPECT_GE(collection->capacity(), collection->size());

    add_entries(1);
    EXPECT_GE(collection->capacity(), collection->size());

    add_entries(4); // total = 5
    EXPECT_GE(collection->capacity(), collection->size());

    add_entries(5); // total = 10
    EXPECT_GE(collection->capacity(), collection->size());
}

// 5. Verify resize() can increase the number of vector elements.
TEST_F(CollectionTest, ResizeIncreasesCollectionSize)
{
    add_entries(5);
    ASSERT_EQ(collection->size(), 5u);

    collection->resize(10);

    EXPECT_EQ(collection->size(), 10u);
    EXPECT_GE(collection->capacity(), collection->size());
}

// 6. Verify resize() can decrease the number of vector elements.
TEST_F(CollectionTest, ResizeDecreasesCollectionSize)
{
    add_entries(10);
    ASSERT_EQ(collection->size(), 10u);

    collection->resize(5);

    EXPECT_EQ(collection->size(), 5u);
    EXPECT_FALSE(collection->empty());
}

// 7. Verify resize(0) removes every element from the vector.
TEST_F(CollectionTest, ResizeDecreasesCollectionToZero)
{
    add_entries(5);
    ASSERT_FALSE(collection->empty());

    collection->resize(0);

    EXPECT_TRUE(collection->empty());
    EXPECT_EQ(collection->size(), 0u);
}

// 8. Verify clear() erases all vector elements.
TEST_F(CollectionTest, ClearErasesCollection)
{
    add_entries(5);
    ASSERT_EQ(collection->size(), 5u);

    collection->clear();

    EXPECT_TRUE(collection->empty());
    EXPECT_EQ(collection->size(), 0u);
}

// 9. Verify erase(begin, end) removes the complete range.
TEST_F(CollectionTest, EraseRangeErasesCollection)
{
    add_entries(5);
    ASSERT_EQ(collection->size(), 5u);

    collection->erase(collection->begin(), collection->end());

    EXPECT_TRUE(collection->empty());
    EXPECT_EQ(collection->size(), 0u);
}

// 10. reserve() can increase capacity without changing size.
TEST_F(CollectionTest, ReserveIncreasesCapacityWithoutChangingSize)
{
    add_entries(5);
    ASSERT_EQ(collection->size(), 5u);

    const auto originalSize = collection->size();
    const auto requestedCapacity = collection->capacity() + 10;

    collection->reserve(requestedCapacity);

    EXPECT_EQ(collection->size(), originalSize);
    EXPECT_GE(collection->capacity(), requestedCapacity);
}

// 11. Negative test: at() must throw when the index is out of bounds.
TEST_F(CollectionTest, AtThrowsOutOfRangeForInvalidIndex)
{
    ASSERT_TRUE(collection->empty());

    EXPECT_THROW(collection->at(0), std::out_of_range);
}

// 12. Custom positive test: push_back stores the value at the end.
TEST_F(CollectionTest, PushBackStoresExpectedValue)
{
    const int expectedValue = 42;

    collection->push_back(expectedValue);

    ASSERT_EQ(collection->size(), 1u);
    EXPECT_EQ(collection->back(), expectedValue);
}

// 13. Custom negative test: an index equal to size() is out of range.
TEST_F(CollectionTest, AtThrowsWhenIndexEqualsSize)
{
    add_entries(5);
    ASSERT_EQ(collection->size(), 5u);

    EXPECT_THROW(collection->at(collection->size()), std::out_of_range);
}
