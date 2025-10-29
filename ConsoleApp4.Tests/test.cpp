#include "pch.h"
#include "gtest/gtest.h"
#include "manager.h"
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

// === УСПЕШНЫЕ ПРОВЕРКИ ===

TEST(ArtefactManager, AddAphorism_Success) {
    ArtefactManager m;
    m.addAphorism("Мудрость — сила", "Толстой", 1900);
    EXPECT_EQ(m.size(), 1);
}

TEST(ArtefactManager, AddProverb_Success) {
    ArtefactManager m;
    m.addProverb("Без труда не выловишь и рыбку из пруда", "Россия", 1800);
    EXPECT_EQ(m.size(), 1);
}

TEST(ArtefactManager, RemoveByAuthor_Success) {
    ArtefactManager m;
    m.addAphorism("Знание — сила", "Бэкон", 1605);
    m.addProverb("Тише едешь — дальше будешь", "Россия", 1800);
    m.removeByAuthor("Бэкон");
    EXPECT_EQ(m.size(), 1);
}

TEST(ArtefactManager, RemoveByYear_Success) {
    ArtefactManager m;
    m.addAphorism("Cogito, ergo sum", "Декарт", 1637);
    m.addProverb("Тише едешь — дальше будешь", "Россия", 1800);
    m.removeByYear(1637);
    EXPECT_EQ(m.size(), 1);
}


// === ИСКЛЮЧИТЕЛЬНЫЕ СИТУАЦИИ ===

// Пустое содержание
TEST(ArtefactManager, AddAphorism_EmptyContent_Throws) {
    ArtefactManager m;
    EXPECT_THROW(m.addAphorism("", "Автор", 1900), std::invalid_argument);
}

// Пустой автор
TEST(ArtefactManager, AddAphorism_EmptyAuthor_Throws) {
    ArtefactManager m;
    EXPECT_THROW(m.addAphorism("Мудрость", "", 1900), std::invalid_argument);
}

// Пустая страна
TEST(ArtefactManager, AddProverb_EmptyCountry_Throws) {
    ArtefactManager m;
    EXPECT_THROW(m.addProverb("Пословица", "", 1900), std::invalid_argument);
}

// Удаление по несуществующему автору (ничего не меняется)
TEST(ArtefactManager, RemoveByAuthor_NotFound) {
    ArtefactManager m;
    m.addAphorism("Знание — сила", "Бэкон", 1605);
    m.removeByAuthor("Платон");
    EXPECT_EQ(m.size(), 1);
}

// Удаление по несуществующему году (ничего не меняется)
TEST(ArtefactManager, RemoveByYear_NotFound) {
    ArtefactManager m;
    m.addAphorism("Cogito, ergo sum", "Декарт", 1637);
    m.removeByYear(2000);
    EXPECT_EQ(m.size(), 1);
}