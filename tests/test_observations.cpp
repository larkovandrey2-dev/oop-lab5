#include "observation_tree.hpp"

#include <gtest/gtest.h>
#include <sstream>
#include <utility>

static void fill_tree(ObservationTree& tree) {
    tree.add(Observation("Москва", 0, 50));
    tree.add(Observation("Казань", -5, 60));
    tree.add(Observation("Сочи", 5, 70));
}

static std::string print(const ObservationArray& array) {
    std::ostringstream output;
    output << array;
    return output.str();
}

TEST(Tree, Empty) {
    ObservationTree tree;
    AllObservations all;
    EXPECT_TRUE(tree.empty());
    EXPECT_EQ(tree.size(), 0u);
    EXPECT_EQ(tree.height(), 0u);
    EXPECT_TRUE(tree.select(all).empty());
}

TEST(Tree, AddAndDuplicate) {
    ObservationTree tree;
    EXPECT_TRUE(tree.add(Observation("Москва", 0, 50)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_FALSE(tree.add(Observation("Казань", 0, 60)));
    EXPECT_EQ(tree.size(), 1u);
}

TEST(Tree, Find) {
    ObservationTree tree;
    fill_tree(tree);
    auto found = tree.find(Observation("", -5, 0)).lock();
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->city(), "Казань");
    EXPECT_DOUBLE_EQ(found->humidity(), 60);
    EXPECT_TRUE(tree.find(Observation("", 99, 0)).expired());
    tree.remove(Observation("", -5, 0));
    EXPECT_TRUE(tree.find(Observation("", -5, 0)).expired());
}

TEST(Tree, HeightAndMove) {
    ObservationTree tree;
    tree.add(Observation("", 0, 0));
    EXPECT_EQ(tree.height(), 1u);
    tree.add(Observation("", -5, 0));
    EXPECT_EQ(tree.height(), 2u);
    ObservationTree moved(std::move(tree));
    EXPECT_TRUE(tree.empty());
    EXPECT_EQ(moved.size(), 2u);
    tree = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(tree.size(), 2u);
}

TEST(Tree, Traversal) {
    ObservationTree tree;
    fill_tree(tree);
    AllObservations all;
    EXPECT_EQ(print(tree.select(all)), "3\nКазань -5 60\nМосква 0 50\nСочи 5 70\n");
    EXPECT_EQ(print(tree.select(all, true)), "3\nСочи 5 70\nМосква 0 50\nКазань -5 60\n");
    EXPECT_EQ(tree.size(), 3u);
    EXPECT_EQ(tree.height(), 2u);
}

TEST(Tree, RemoveLeaf) {
    ObservationTree tree;
    fill_tree(tree);
    AllObservations all;
    EXPECT_TRUE(tree.remove(Observation("", -5, 0)));
    EXPECT_EQ(tree.size(), 2u);
    EXPECT_EQ(print(tree.select(all)), "2\nМосква 0 50\nСочи 5 70\n");
}

TEST(Tree, RemoveOneChild) {
    ObservationTree tree;
    fill_tree(tree);
    tree.add(Observation("Мурманск", -10, 80));
    AllObservations all;
    EXPECT_TRUE(tree.remove(Observation("", -5, 0)));
    EXPECT_EQ(tree.size(), 3u);
    EXPECT_EQ(print(tree.select(all)), "3\nМурманск -10 80\nМосква 0 50\nСочи 5 70\n");
}

TEST(Tree, RemoveTwoChildren) {
    ObservationTree tree;
    fill_tree(tree);
    tree.add(Observation("Воронеж", 2, 40));
    AllObservations all;
    EXPECT_TRUE(tree.remove(Observation("", 0, 0)));
    EXPECT_EQ(tree.size(), 3u);
    EXPECT_EQ(print(tree.select(all)), "3\nКазань -5 60\nВоронеж 2 40\nСочи 5 70\n");
}

TEST(Tree, RemoveMissing) {
    ObservationTree tree;
    fill_tree(tree);
    AllObservations all;
    EXPECT_FALSE(tree.remove(Observation("", 99, 0)));
    EXPECT_EQ(tree.size(), 3u);
    EXPECT_EQ(print(tree.select(all)), "3\nКазань -5 60\nМосква 0 50\nСочи 5 70\n");
}

TEST(Tree, Criteria) {
    ObservationTree tree;
    fill_tree(tree);
    TemperatureBelow frost(0);
    TemperatureBelow none(-10);
    AllObservations all;
    EXPECT_EQ(print(tree.select(frost)), "1\nКазань -5 60\n");
    EXPECT_EQ(tree.select(all).size(), 3u);
    EXPECT_TRUE(tree.select(none).empty());
}

TEST(Array, Copy) {
    ObservationTree tree;
    fill_tree(tree);
    AllObservations all;
    ObservationArray original = tree.select(all);
    ObservationArray copy(original);
    ObservationArray assigned;
    assigned = original;
    copy.add(original[0]);
    EXPECT_EQ(original.size(), 3u);
    EXPECT_EQ(copy.size(), 4u);
    tree.remove(Observation("", 0, 0));
    EXPECT_TRUE(original[1].expired());
    EXPECT_TRUE(copy[1].expired());
    EXPECT_TRUE(assigned[1].expired());
}

TEST(Array, Move) {
    ObservationTree tree;
    fill_tree(tree);
    AllObservations all;
    ObservationArray original = tree.select(all);
    ObservationArray moved(std::move(original));
    EXPECT_TRUE(original.empty());
    EXPECT_EQ(moved.size(), 3u);
    original = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(print(original), "3\nКазань -5 60\nМосква 0 50\nСочи 5 70\n");
}

TEST(Array, Expiration) {
    ObservationTree tree;
    fill_tree(tree);
    TemperatureBelow frost(0);
    ObservationArray selected = tree.select(frost);
    tree.remove(Observation("", -5, 0));
    EXPECT_EQ(selected.size(), 1u);
    EXPECT_EQ(selected[0].lock(), nullptr);
    EXPECT_EQ(print(selected), "1\nзапись удалена\n");
}

TEST(Observation, Lifetime) {
    EXPECT_EQ(Observation::alive_count(), 0u);
    ObservationArray selected;
    {
        ObservationTree tree;
        fill_tree(tree);
        AllObservations all;
        selected = tree.select(all);
        EXPECT_EQ(Observation::alive_count(), 3u);
        tree.remove(Observation("", 0, 0));
        EXPECT_EQ(Observation::alive_count(), 2u);
    }
    EXPECT_EQ(Observation::alive_count(), 0u);
    EXPECT_TRUE(selected[0].expired());
    EXPECT_TRUE(selected[2].expired());
}
