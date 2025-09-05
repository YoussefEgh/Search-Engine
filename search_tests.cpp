#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "include/search.h"

using namespace std;
using namespace testing;

TEST(CleanToken, CheckAlpha) {
  ASSERT_THAT(cleanToken("&&>()@*!(@)*&*"), StrEq(""));
}

TEST(CleanToken, CheckNumbers) {
  ASSERT_THAT(cleanToken("Hello12345"), StrEq("hello12345"));
}

TEST(CleanToken, OneLetter) {
  ASSERT_THAT(cleanToken("x"), StrEq("x"));
}

TEST(CleanToken, PunctuationSpam) {
  ASSERT_THAT(cleanToken("......x......"), StrEq("x"));
}

TEST(CleanToken, PunctuationSpam1) {
  ASSERT_THAT(cleanToken(".x.x"), StrEq("x.x"));
}

TEST(CleanToken, PunctuationSpam2) {
  ASSERT_THAT(cleanToken("x.x"), StrEq("x.x"));
}

TEST(CleanToken, Ending) {
  ASSERT_THAT(cleanToken("e.g.'"), StrEq("e.g"));
}


TEST(GatherTokens, TrailingSpacing) {
  string text = "THIS IS  IS FUN            ";
  set<string> expected = {"this", "is", "fun"};

  EXPECT_THAT(gatherTokens(text), ContainerEq(expected))
      << "text=\"" << text << "\"";
}
TEST(GatherTokens, LeadingSpacing) {
  string text = "            THIS IS  IS FUN";
  set<string> expected = {"this", "is", "fun"};

  EXPECT_THAT(gatherTokens(text), ContainerEq(expected))
      << "text=\"" << text << "\"";
}

TEST(GatherTokens, SpacingBetweenWords) {
  string text = "Hello    There";
  set<string> expected = {"hello", "there"};

  EXPECT_THAT(gatherTokens(text), ContainerEq(expected))
      << "text=\"" << text << "\"";
}



TEST(BuildIndex, TinyTxt) {
  string filename = "data/tiny.txt";
  map<string, set<string>> expectedIndex = {
      {"eggs", {"www.shoppinglist.com"}},
      {"milk", {"www.shoppinglist.com"}},
      {"fish", {"www.shoppinglist.com", "www.dr.seuss.net"}},
      {"bread", {"www.shoppinglist.com"}},
      {"cheese", {"www.shoppinglist.com"}},
      {"red", {"www.rainbow.org", "www.dr.seuss.net"}},
      {"gre-en", {"www.rainbow.org"}},
      {"orange", {"www.rainbow.org"}},
      {"yellow", {"www.rainbow.org"}},
      {"blue", {"www.rainbow.org", "www.dr.seuss.net"}},
      {"indigo", {"www.rainbow.org"}},
      {"violet", {"www.rainbow.org"}},
      {"one", {"www.dr.seuss.net"}},
      {"two", {"www.dr.seuss.net"}},
      {"i'm", {"www.bigbadwolf.com"}},
      {"not", {"www.bigbadwolf.com"}},
      {"trying", {"www.bigbadwolf.com"}},
      {"to", {"www.bigbadwolf.com"}},
      {"eat", {"www.bigbadwolf.com"}},
      {"you", {"www.bigbadwolf.com"}},
  };
  map<string, set<string>> studentIndex;
  int studentNumProcesed = buildIndex(filename, studentIndex);

  string indexTestFeedback =
      "buildIndex(\"" + filename + "\", ...) index incorrect\n";
  EXPECT_THAT(studentIndex, ContainerEq(expectedIndex)) << indexTestFeedback;

  string retTestFeedback =
      "buildIndex(\"" + filename + "\", ...) return value incorrect\n";
  EXPECT_THAT(studentNumProcesed, Eq(4)) << retTestFeedback;
}

TEST(BuildIndex, IncorrectFile) {
  string filename = "data/incorrect.txt";

  map<string, set<string>> studentIndex;
  int studentNumProcesed = buildIndex(filename, studentIndex);

  string indexTestFeedback =
      "buildIndex(\"" + filename + "\", ...) index incorrect\n";
  EXPECT_THAT(studentNumProcesed, 0) << "Incorrect file";
}



map<string, set<string>> INDEX = {
    {"hello", {"example.com", "uic.edu"}},
    {"there", {"example.com"}},
    {"according", {"uic.edu"}},
    {"to", {"uic.edu"}},
    {"all", {"example.com", "uic.edu", "random.org"}},
    {"known", {"uic.edu"}},
    {"laws", {"random.org"}},
    {"of", {"random.org"}},
    {"aviation", {"random.org"}},
    {"a", {"uic.edu", "random.org"}},
};

TEST(FindQueryMatches, FirstTermNotFound) {
  set<string> expected;

  expected = {};
  EXPECT_THAT(findQueryMatches(INDEX, "notfound"), ContainerEq(expected));

  EXPECT_THAT(findQueryMatches(INDEX, "hello +notfound"), ContainerEq(expected));
}

TEST(FindQueryMatches, SecondTermNotFound) {
  set<string> expected;

  expected = {};
  EXPECT_THAT(findQueryMatches(INDEX, "hello +notfound"), ContainerEq(expected));
}

TEST(FindQueryMatches, ThirdTermNotFound) {
  set<string> expected;

  expected = {"example.com", "uic.edu"};
  EXPECT_THAT(findQueryMatches(INDEX, "hello +all -notfound"), ContainerEq(expected));
}

TEST(FindQueryMatches, UnmodifiedTermNotFound) {
  set<string> expected;

  expected = {"example.com", "uic.edu"};
  EXPECT_THAT(findQueryMatches(INDEX, "hello notfound"), ContainerEq(expected));
}