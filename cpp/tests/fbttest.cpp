#define BOOST_TEST_MODULE StructuresTest
#include <boost/test/included/unit_test.hpp>

#include "../fbt.hpp"
#include <string>
#include <iostream>
#include <cassert>

using namespace std;

BOOST_AUTO_TEST_SUITE(FbTreeTests)

BOOST_AUTO_TEST_CASE(Add_Search_Test)
{
    FbTree t;
    t.add(1);
    t.add(2);
    t.add(3);
    t.add(4);
    t.add(5);
    t.add(10);
    t.add(8);
    t.add(7);

    BOOST_CHECK(t.search(1) != nullptr);
    BOOST_CHECK_EQUAL(t.search(1)->key, 1);
    BOOST_CHECK_EQUAL(t.search(2)->key, 2);
    BOOST_CHECK_EQUAL(t.search(3)->key, 3);
    BOOST_CHECK_EQUAL(t.search(4)->key, 4);
    BOOST_CHECK_EQUAL(t.search(5)->key, 5);
    BOOST_CHECK_EQUAL(t.search(10)->key, 10);
    BOOST_CHECK_EQUAL(t.search(8)->key, 8);
    BOOST_CHECK_EQUAL(t.search(7)->key, 7);
    
    BOOST_CHECK(t.search(0) == nullptr);
    BOOST_CHECK(t.search(100) == nullptr);

    std::string a = "";
    t.BFS(a);
    BOOST_CHECK(!a.empty());

    BOOST_CHECK(t.isFull());

    FbTree t2;
    t2.add(5);
    t2.add(4);
    t2.add(3);
    t2.add(2);
    t2.add(1);
    t2.add(-5);
    t2.add(-3);
    t2.add(-2);

    BOOST_CHECK_EQUAL(t2.search(5)->key, 5);
    BOOST_CHECK_EQUAL(t2.search(4)->key, 4);
    BOOST_CHECK_EQUAL(t2.search(3)->key, 3);
    BOOST_CHECK_EQUAL(t2.search(2)->key, 2);
    BOOST_CHECK_EQUAL(t2.search(1)->key, 1);
    BOOST_CHECK_EQUAL(t2.search(-5)->key, -5);
    BOOST_CHECK_EQUAL(t2.search(-3)->key, -3);
    BOOST_CHECK_EQUAL(t2.search(-2)->key, -2);
    BOOST_CHECK(t2.search(0) == nullptr);

    t2.BFS(a);
    BOOST_CHECK(!a.empty());
    BOOST_CHECK(t2.isFull());
}

BOOST_AUTO_TEST_CASE(Remove_Test)
{
    FbTree t;
    t.add(1);
    t.add(2);
    t.add(3);
    t.add(4);
    t.add(5);
    t.add(10);
    t.add(8);

    BOOST_CHECK(t.search(2) != nullptr);
    BOOST_CHECK(t.isFull());

    t.remove(2);
    BOOST_CHECK(t.search(2) == nullptr);
    BOOST_CHECK(t.isFull()); // должно остаться полным

    t.remove(8);
    BOOST_CHECK(t.search(8) == nullptr);
    BOOST_CHECK(t.isFull());

    t.remove(5);
    BOOST_CHECK(t.search(5) == nullptr);
    BOOST_CHECK(t.isFull());

    t.remove(10);
    BOOST_CHECK(t.search(10) == nullptr);
    BOOST_CHECK(t.isFull());

    t.remove(4);
    BOOST_CHECK(t.search(4) == nullptr);
    BOOST_CHECK(t.isFull());

    t.remove(3);
    BOOST_CHECK(t.search(3) == nullptr);
    BOOST_CHECK(t.isFull());

    t.remove(1);
    BOOST_CHECK(t.search(1) == nullptr);
    
    BOOST_CHECK(t.root == nullptr);

    FbTree t2;
    t2.add(5);
    t2.add(4);
    t2.add(3);
    t2.add(2);
    t2.add(1);
    t2.add(-5);
    t2.add(-3);

    BOOST_CHECK(t2.isFull());

    t2.remove(3);
    BOOST_CHECK(t2.search(3) == nullptr);
    BOOST_CHECK(t2.isFull());

    t2.remove(-3);
    BOOST_CHECK(t2.search(-3) == nullptr);
    BOOST_CHECK(t2.isFull());

    t2.remove(5);
    BOOST_CHECK(t2.search(5) == nullptr);
    BOOST_CHECK(t2.isFull());

    t2.remove(-5);
    BOOST_CHECK(t2.search(-5) == nullptr);
    BOOST_CHECK(t2.isFull());

    t2.remove(2);
    BOOST_CHECK(t2.search(2) == nullptr);
    BOOST_CHECK(t2.isFull());

    t2.remove(1);
    BOOST_CHECK(t2.search(1) == nullptr);
    BOOST_CHECK(t2.isFull());

    t2.remove(4);
    BOOST_CHECK(t2.search(4) == nullptr);
    
    BOOST_CHECK(t2.root == nullptr);
}

BOOST_AUTO_TEST_CASE(Print_Test)
{
    FbTree t;
    t.add(1);
    t.add(2);
    t.add(3);
    t.add(4);
    t.add(5);

    std::string output = t.print();
    
    BOOST_CHECK(output.find("Full Binary Tree") != std::string::npos);
    BOOST_CHECK(output.find("BFS:") != std::string::npos);
    BOOST_CHECK(output.find("DFS in order:") != std::string::npos);
    BOOST_CHECK(output.find("DFS post order:") != std::string::npos);
    BOOST_CHECK(output.find("DFS pre order:") != std::string::npos);
    BOOST_CHECK(output.find("Total nodes:") != std::string::npos);
    BOOST_CHECK(output.find("Height:") != std::string::npos);
    
    BOOST_CHECK(output.find("is full") != std::string::npos);
    
    std::string bfs;
    t.BFS(bfs);
    BOOST_CHECK(!bfs.empty());
    
    std::string inorder;
    t.DFSin(inorder);
    BOOST_CHECK(!inorder.empty());
    
    std::string preorder;
    t.DFSpre(preorder);
    BOOST_CHECK(!preorder.empty());
    
    std::string postorder;
    t.DFSpost(postorder);
    BOOST_CHECK(!postorder.empty());
}

BOOST_AUTO_TEST_CASE(IO_Test)
{
    string textTestFile = ".texttestfile";
    string binTestFile = ".bintestfile";
    
    FbTree *t = new FbTree();
    BOOST_CHECK_NO_THROW(t->writeToFile(textTestFile));
    BOOST_CHECK_NO_THROW(t->writeToFileBinary(binTestFile));
    delete t;
    
    t = new FbTree(textTestFile, false);
    std::string a;
    t->BFS(a);
    BOOST_CHECK_EQUAL(a, "");
    BOOST_CHECK(t->root == nullptr);
    delete t;
    
    t = new FbTree(binTestFile, true);
    t->BFS(a);
    BOOST_CHECK_EQUAL(a, "");
    BOOST_CHECK(t->root == nullptr);
    delete t;
    
    t = new FbTree();
    t->add(1);
    t->add(2);
    t->add(3);
    t->add(4);
    t->add(5);
    
    BOOST_CHECK_NO_THROW(t->writeToFile(textTestFile));
    BOOST_CHECK_NO_THROW(t->writeToFileBinary(binTestFile));
    
    FbTree textTree(textTestFile, false);
    std::string tS, S;
    t->BFS(S);
    textTree.BFS(tS);
    BOOST_CHECK_EQUAL(tS, S);
    
    FbTree binTree(binTestFile, true);
    std::string bS;
    binTree.BFS(bS);
    BOOST_CHECK_EQUAL(bS, S);
    
    BOOST_CHECK(textTree.isFull());
    BOOST_CHECK(binTree.isFull());
    BOOST_CHECK(t->isFull());
    
    delete t;
    
    string badPath = "/.txt....";
    FbTree testTree;
    testTree.add(1);
    
    BOOST_CHECK_THROW(testTree.writeToFile(badPath), std::ios_base::failure);
    BOOST_CHECK_THROW(testTree.writeToFileBinary(badPath), std::ios_base::failure);
    BOOST_CHECK_THROW(new FbTree(badPath, true), std::ios_base::failure);
    BOOST_CHECK_THROW(new FbTree(badPath, false), std::ios_base::failure);
    
    string badFile = ".badfile";
    ofstream ofs(badFile);
    ofs << "text";
    ofs.close();
    
    BOOST_CHECK_THROW(new FbTree(badFile, true), std::ios_base::failure);
    BOOST_CHECK_THROW(new FbTree(badFile, false), std::ios_base::failure);
    
    remove(textTestFile.c_str());
    remove(binTestFile.c_str());
    remove(badFile.c_str());
}

BOOST_AUTO_TEST_CASE(Fullness_Test)
{
    FbTree emptyTree;
    BOOST_CHECK(emptyTree.isFull());
    
    FbTree singleTree;
    singleTree.add(1);
    BOOST_CHECK(singleTree.isFull());
    
    FbTree threeTree;
    threeTree.add(2);
    threeTree.add(1);
    threeTree.add(3);
    BOOST_CHECK(threeTree.isFull());
    
    FbTree sevenTree;
    for(int i = 1; i <= 7; i++) {
        sevenTree.add(i);
    }
    BOOST_CHECK(sevenTree.isFull());
    
    sevenTree.remove(7);
    BOOST_CHECK(sevenTree.isFull());
    
    sevenTree.remove(6);
    BOOST_CHECK(sevenTree.isFull());
}

BOOST_AUTO_TEST_CASE(DFSTraversals_Test)
{
    FbTree t;
    t.add(4);
    t.add(2);
    t.add(6);
    t.add(1);
    t.add(3);
    t.add(5);
    t.add(7);
    
    std::string inorder, preorder, postorder, bfs;
    
    t.DFSin(inorder);
    t.DFSpre(preorder);
    t.DFSpost(postorder);
    t.BFS(bfs);
    
    BOOST_CHECK(!inorder.empty());
    BOOST_CHECK(!preorder.empty());
    BOOST_CHECK(!postorder.empty());
    BOOST_CHECK(!bfs.empty());
    
    BOOST_CHECK(inorder != preorder);
    BOOST_CHECK(inorder != postorder);
    BOOST_CHECK(preorder != postorder);
    
    BOOST_CHECK(bfs.find("4 ") == 0);
}

BOOST_AUTO_TEST_SUITE_END()