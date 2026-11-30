#include "stack.h"

#include <gtest/gtest.h>

TEST(Stack, can_create_stack_with_pisitive_lenght)
{
	ASSERT_NO_THROW(Stack<int> s(5));
}

TEST(Stack, cant_create_too_large_stack)
{
	ASSERT_ANY_THROW(Stack<int> s(MAX_STACK_SIZE + 1));
}

TEST(Stack, throws_when_create_stack_with_negative_lenght)
{
	ASSERT_ANY_THROW(Stack<int> s(-5));
}

TEST(Stack, can_create_copied_stack)
{
	Stack<int> s(10);
	ASSERT_NO_THROW(Stack<int> s1(s));
}

TEST(Stack, copied_stack_is_equal_to_source_one)
{
	Stack<int> s(4);
	for (int i = 0; i < 3; i++) s.push(i);
	Stack<int> s1(s);
	EXPECT_EQ(s, s1);
}

TEST(Stack, copied_stack_has_its_own_memory)
{
	Stack<int>s(4);
	for (int i = 0; i < 3; i++) s.push(i);
	Stack<int> s1(s);
	s1.pop();
	EXPECT_NE(s, s1);
}

TEST(Stack, can_assign_stack_to_itself)
{
	Stack<int>s(4);
	EXPECT_NO_THROW(s = s);
}

TEST(Stack, can_push_element)
{
	Stack<int> s(4);
	EXPECT_NO_THROW(s.push(1));
}

TEST(Stack, cant_push_element_when_stack_is_full)
{
	Stack<int> s(4);
	for (int i = 0; i < 3; i++) s.push(i);
	ASSERT_ANY_THROW(s.push(5));
}

TEST(Stack, can_pop_element)
{
	Stack<int> s(4);
	for (int i = 0; i < 3; i++) s.push(i);
	EXPECT_NO_THROW(s.pop());
}

TEST(Stack, cant_pop_when_stack_is_empty)
{
	Stack<int> s(4);
	ASSERT_ANY_THROW(s.pop());
}

TEST(Stack, can_get_top_element)
{
	Stack<int> s(4);
	for (int i = 0; i < 3; i++) s.push(i);
	EXPECT_NO_THROW(s.top());
}

TEST(Stack, cant_get_top_element_when_stack_is_empty)
{
	Stack<int> s(4);
	ASSERT_ANY_THROW(s.top());
}

