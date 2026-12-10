#include "BinarySearchTree.hpp"
#include "unit_test_framework.hpp"


TEST(test_empty_tree) {
    BinarySearchTree <double> elts;
    ASSERT_TRUE(elts.empty());
}
TEST(test_empty_one_elt){
    BinarySearchTree<double> elts;
    elts.insert(2.0);
    ASSERT_FALSE(elts.empty());
}

TEST(test_height_size_empty){
    BinarySearchTree<int> elts;
    ASSERT_EQUAL(elts.height(), 0u);
    ASSERT_EQUAL(elts.size(), 0u);
}

TEST(test_height_size_one_elt){
    BinarySearchTree<int> elts;
    elts.insert(2);
    ASSERT_EQUAL(elts.height(), 1u);
    ASSERT_EQUAL(elts.size(), 1u);
}

TEST(test_height_vs_size){
    BinarySearchTree<int> elts;
    elts.insert(5);
    elts.insert(4);
    elts.insert(3);
    elts.insert(2);
    elts.insert(7);
    ASSERT_EQUAL(elts.height(), 4u);
    ASSERT_EQUAL(elts.size(), 5u);
}

TEST(test_traverse){
    BinarySearchTree<int> elts;
    elts.insert(8);
    elts.insert(6);
    elts.insert(7);
    elts.insert(3);
    elts.insert(10);
    elts.insert(13);

    std::ostringstream io;
    elts.traverse_inorder(io);
    ASSERT_EQUAL("3 6 7 8 10 13 ", io.str())

    std::ostringstream po;
    elts.traverse_preorder(po);
    ASSERT_EQUAL("8 6 3 7 10 13 ", po.str());

}


TEST(test_sorting_invariants_empty){
    BinarySearchTree<int> elts;
    ASSERT_TRUE(elts.check_sorting_invariant());
}

TEST(test_sorting_invariants_broken_tree_left){
    BinarySearchTree<int> elts;
    elts.insert(8);
    elts.insert(6);
    elts.insert(7);
    elts.insert(3);
    elts.insert(10);
    elts.insert(13);

    *elts.find(8) = 1;
    ASSERT_FALSE(elts.check_sorting_invariant());
}

TEST(test_sorting_invariants_broken_tree_right){
    BinarySearchTree<int> elts;
    elts.insert(8);
    elts.insert(6);
    elts.insert(7);
    elts.insert(3);
    elts.insert(10);
    elts.insert(13);

    *elts.find(10) = 4;
    ASSERT_FALSE(elts.check_sorting_invariant());
}

TEST(test_sorting_invariants_broken_sub_tree){
    BinarySearchTree<int> elts;
    elts.insert(8);
    elts.insert(6);
    elts.insert(7);
    elts.insert(3);
    elts.insert(10);
    elts.insert(13);

    *elts.find(7) = 9;
    ASSERT_FALSE(elts.check_sorting_invariant());
}

TEST(test_copy_ctor){
    BinarySearchTree<int> elts;
    elts.insert(8);
    elts.insert(6);
    elts.insert(7);
    elts.insert(3);
    elts.insert(10);
    elts.insert(13);

    BinarySearchTree<int> copy(elts);

    std::ostringstream e;
    elts.traverse_preorder(e);
    std::ostringstream c;
    copy.traverse_preorder(c);

    ASSERT_EQUAL(elts.height(), copy.height());
    ASSERT_EQUAL("8 6 3 7 10 13 ", c.str());
}

TEST(test_copy_indep){
    BinarySearchTree<int> elts;
    elts.insert(8);
    elts.insert(6);
    elts.insert(7);
    elts.insert(3);
    elts.insert(10);
    elts.insert(13);
    
    BinarySearchTree<int> copy = elts;
    *copy.find(7) = 9;

    std::ostringstream e;
    elts.traverse_preorder(e);
    std::ostringstream c;
    copy.traverse_preorder(c);

    ASSERT_EQUAL(elts.size(), copy.size());
    ASSERT_EQUAL("8 6 3 7 10 13 ", e.str());
    ASSERT_EQUAL("8 6 3 9 10 13 ", c.str());
}

TEST(test_assignment){
    BinarySearchTree<int> a;
    a.insert(8);
    a.insert(6);
    a.insert(7);
    a.insert(3);
    a.insert(10);
    a.insert(13);

    BinarySearchTree<int> b;
    b.insert(15);
    b.insert(23);

    a = b;
    std::ostringstream first;
    a.traverse_preorder(first);
    std::ostringstream second;
    b.traverse_preorder(second);

    ASSERT_EQUAL(a.size(), b.size());
    ASSERT_EQUAL(a.height(), b.height());
    ASSERT_EQUAL(first.str(), second.str());

}

TEST(test_min_max_basic){
    BinarySearchTree<int> a;
    a.insert(8);
    a.insert(6);
    a.insert(7);
    a.insert(3);
    a.insert(10);
    a.insert(13);
    ASSERT_EQUAL(3, *a.min_element());
    ASSERT_EQUAL(13, *a.max_element());
}

TEST(test_min_max_one_element){
    BinarySearchTree<int> a;
    a.insert(8);
    ASSERT_EQUAL(8, *a.min_element());
    ASSERT_EQUAL(8, *a.max_element());
}


TEST(test_min_max_empty_tree){
    BinarySearchTree<int> a;
    ASSERT_TRUE(a.min_element() == a.end());
    ASSERT_TRUE(a.max_element() == a.end());
}
TEST_MAIN()
