#include <gtest.h>
#include "tlist.h"

TEST(TList, throws_when_create_list_with_size_greater_than_max)
{
    ASSERT_ANY_THROW(TList<int> list(MAX_SIZE + 1));
}

TEST(TList, throws_when_add_to_full_list)
{
    TList<int> list(MAX_SIZE);
    ASSERT_ANY_THROW(list.AddStart(42));
}

TEST(TList, throws_when_remove_from_empty_list)
{
    TList<int> list;
    ASSERT_ANY_THROW(list.RemoveStart());
}

TEST(TList, throws_when_access_invalid_index_via_operator)
{
    TList<int> list;
    list.AddEnd(1);
    list.AddEnd(2);
    list.AddEnd(3);
    ASSERT_ANY_THROW(list[5]);
    ASSERT_ANY_THROW(list[-1]);
}

TEST(TList, can_create_moved_list)
{
    TList<int> list1;
    list1.AddEnd(1);
    list1.AddEnd(2);
    list1.AddEnd(3);
    ASSERT_NO_THROW(TList<int> list2(std::move(list1)));
}

TEST(TList, moved_list_has_correct_state)
{
    TList<int> list1;
    list1.AddEnd(42);
    list1.AddEnd(24);
    TList<int> list2(std::move(list1));

    ASSERT_EQ(list2.GetSize(), 2);
    ASSERT_EQ(list2[0], 42);
    ASSERT_EQ(list2[1], 24);
}

TEST(TList, can_add_and_remove_elements_at_start)
{
    TList<int> list;
    list.AddStart(1);
    list.AddStart(2);
    list.AddStart(3);

    ASSERT_EQ(list.GetSize(), 3);
    ASSERT_EQ(list.RemoveStart(), 3);
    ASSERT_EQ(list.RemoveStart(), 2);
    ASSERT_EQ(list.RemoveStart(), 1);
    ASSERT_EQ(list.GetSize(), 0);
}

TEST(TList, can_add_and_remove_elements_at_end)
{
    TList<int> list;
    list.AddEnd(1);
    list.AddEnd(2);
    list.AddEnd(3);

    ASSERT_EQ(list.GetSize(), 3);
    ASSERT_EQ(list.RemoveEnd(), 3);
    ASSERT_EQ(list.RemoveEnd(), 2);
    ASSERT_EQ(list.RemoveEnd(), 1);
    ASSERT_EQ(list.GetSize(), 0);
}

TEST(TList, can_add_element_at_specific_index)
{
    TList<int> list;
    list.AddEnd(1);
    list.AddEnd(3);
    list.Add(2, 1);

    ASSERT_EQ(list.GetSize(), 3);
    ASSERT_EQ(list[0], 1);
    ASSERT_EQ(list[1], 2);
    ASSERT_EQ(list[2], 3);
}

TEST(TList, can_remove_element_at_specific_index)
{
    TList<int> list;
    list.AddEnd(1);
    list.AddEnd(2);
    list.AddEnd(3);

    ASSERT_EQ(list.Remove(1), 2);
    ASSERT_EQ(list.GetSize(), 2);
    ASSERT_EQ(list[0], 1);
    ASSERT_EQ(list[1], 3);
}

TEST(TList, can_check_empty_and_full)
{
    TList<int> list;
    ASSERT_TRUE(list.IsEmpty());
    ASSERT_FALSE(list.IsFull());

    for (int i = 0; i < MAX_SIZE; i++) {
        list.AddEnd(i);
    }

    ASSERT_FALSE(list.IsEmpty());
    ASSERT_TRUE(list.IsFull());
}

TEST(TList, can_concatenate_lists)
{
    TList<int> list1;
    list1.AddEnd(1);
    list1.AddEnd(2);

    TList<int> list2;
    list2.AddEnd(3);
    list2.AddEnd(4);

    TList<int> result = list1 + list2;

    ASSERT_EQ(result.GetSize(), 4);
    ASSERT_EQ(result[0], 1);
    ASSERT_EQ(result[1], 2);
    ASSERT_EQ(result[2], 3);
    ASSERT_EQ(result[3], 4);
}

TEST(TList, can_assign_lists)
{
    TList<int> list1;
    list1.AddEnd(1);
    list1.AddEnd(2);
    list1.AddEnd(3);

    TList<int> list2;
    list2 = list1;

    ASSERT_EQ(list2.GetSize(), 3);
    ASSERT_EQ(list2[0], 1);
    ASSERT_EQ(list2[1], 2);
    ASSERT_EQ(list2[2], 3);
}

TEST(TList, can_compare_lists_for_equality)
{
    TList<int> list1;
    list1.AddEnd(1);
    list1.AddEnd(2);
    list1.AddEnd(3);

    TList<int> list2;
    list2.AddEnd(1);
    list2.AddEnd(2);
    list2.AddEnd(3);

    TList<int> list3;
    list3.AddEnd(1);
    list3.AddEnd(2);

    ASSERT_TRUE(list1 == list2);
    ASSERT_FALSE(list1 == list3);
    ASSERT_TRUE(list1 != list3);
}

TEST(TList, can_handle_circular_structure)
{
    TList<int> list;
    list.AddEnd(1);
    list.AddEnd(2);
    list.AddEnd(3);

    // Проверяем, что список циклический
    ASSERT_EQ(list[0], 1);
    ASSERT_EQ(list[1], 2);
    ASSERT_EQ(list[2], 3);

    // Добавляем в начало - должен оставаться циклическим
    list.AddStart(0);
    ASSERT_EQ(list[0], 0);
    ASSERT_EQ(list[3], 3);
}

TEST(TList, throws_when_add_at_invalid_index)
{
    TList<int> list;
    list.AddEnd(1);

    ASSERT_ANY_THROW(list.Add(2, 5));   // Индекс больше размера
    ASSERT_ANY_THROW(list.Add(2, -1));  // Отрицательный индекс
}

TEST(TList, can_handle_single_element_list)
{
    TList<int> list;
    list.AddStart(42);

    ASSERT_EQ(list.GetSize(), 1);
    ASSERT_EQ(list[0], 42);
    ASSERT_EQ(list.RemoveStart(), 42);
    ASSERT_TRUE(list.IsEmpty());
}

TEST(TList, copy_constructor_creates_independent_copy)
{
    TList<int> list1;
    list1.AddEnd(1);
    list1.AddEnd(2);

    TList<int> list2(list1);
    list2.AddEnd(3);

    ASSERT_EQ(list1.GetSize(), 2);
    ASSERT_EQ(list2.GetSize(), 3);
}