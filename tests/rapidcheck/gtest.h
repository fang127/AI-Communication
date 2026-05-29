#pragma once

#include <gtest/gtest.h>
#include <rapidcheck.h>
#include <rapidcheck/detail/ExecFixture.h>

#include <string>
#include <utility>

namespace agent_rpc::test {

template <typename Testable>
void checkRapidCheckProperty(const std::string &name, Testable &&testable) {
    EXPECT_TRUE(::rc::check(name, std::forward<Testable>(testable)));
}

} // namespace agent_rpc::test

// Conan 的 rapidcheck 包没有安装 extras/gtest 头文件，这里提供测试所需的轻量适配宏。
#define RC_GTEST_PROP(TestCase, Name, ArgList)                                                                     \
    void rapidCheck_propImpl_##TestCase##_##Name ArgList;                                                          \
                                                                                                                   \
    TEST(TestCase, Name) {                                                                                         \
        ::agent_rpc::test::checkRapidCheckProperty(#TestCase "." #Name, &rapidCheck_propImpl_##TestCase##_##Name); \
    }                                                                                                              \
                                                                                                                   \
    void rapidCheck_propImpl_##TestCase##_##Name ArgList

#define RC_GTEST_FIXTURE_PROP(Fixture, Name, ArgList)                                                     \
    class RapidCheckPropImpl_##Fixture##_##Name : public Fixture {                                        \
    public:                                                                                               \
        void rapidCheck_fixtureSetUp() { SetUp(); }                                                       \
        void rapidCheck_fixtureTearDown() { TearDown(); }                                                 \
        void TestBody() override {}                                                                       \
        void operator() ArgList;                                                                          \
    };                                                                                                    \
                                                                                                          \
    TEST(Fixture##_RapidCheck, Name) {                                                                    \
        ::agent_rpc::test::checkRapidCheckProperty(                                                       \
            #Fixture "." #Name, &::rc::detail::ExecFixture<RapidCheckPropImpl_##Fixture##_##Name>::exec); \
    }                                                                                                     \
                                                                                                          \
    void RapidCheckPropImpl_##Fixture##_##Name::operator() ArgList

#define RC_GTEST_TYPED_FIXTURE_PROP(Fixture, Name, ArgList)                                                          \
    template <typename TypeParam>                                                                                    \
    class RapidCheckPropImpl_##Fixture##_##Name : public Fixture<TypeParam> {                                        \
    public:                                                                                                          \
        void rapidCheck_fixtureSetUp() { this->SetUp(); }                                                            \
        void rapidCheck_fixtureTearDown() { this->TearDown(); }                                                      \
        void TestBody() override {}                                                                                  \
        void operator() ArgList;                                                                                     \
    };                                                                                                               \
                                                                                                                     \
    TYPED_TEST(Fixture, Name) {                                                                                      \
        ::agent_rpc::test::checkRapidCheckProperty(                                                                  \
            #Fixture "." #Name, &::rc::detail::ExecFixture<RapidCheckPropImpl_##Fixture##_##Name<TypeParam>>::exec); \
    }                                                                                                                \
                                                                                                                     \
    template <typename TypeParam>                                                                                    \
    void RapidCheckPropImpl_##Fixture##_##Name<TypeParam>::operator() ArgList
