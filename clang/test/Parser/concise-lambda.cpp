// RUN: %clang_cc1 -fsyntax-only -std=c++26 %s -verify

// 1. Basic concise lambda with bare identifier (synthesizing auto&& x)
auto l1 = (x) => x + 1;

// 2. Concise lambda with multiple parameters
auto l2 = (x, y) => x + y;

// 3. Concise lambda with explicit parameter types
auto l3 = (int x) => x + 2;

// 4. Concise lambda with mixed explicit/implicit parameters
auto l4 = (int x, y) => x + y;

// 5. No-parameter concise lambda
auto l5 = () => 42;

// 6. Generic lambda behavior verification
void test_generic() {
  auto identity = (x) => x;
  int a = identity(5);
  double b = identity(3.14);
}

// 7. No captures constraint diagnostics
void test_captures() {
  int local = 10; // expected-note {{'local' declared here}}
  auto bad = () => local; // expected-error {{variable 'local' cannot be implicitly captured in a lambda with no capture-default}} \
                          // expected-note {{lambda expression begins here}} \
                          // expected-note {{capture 'local' by value}} \
                          // expected-note {{capture 'local' by reference}} \
                          // expected-note {{default capture by value}} \
                          // expected-note {{default capture by reference}}
}

// 8. Nested concise lambdas
auto nested = (x) => (y) => x + y; // expected-error {{variable 'x' cannot be implicitly captured in a lambda with no capture-default specified}} \
                                   // expected-note {{'x' declared here}} \
                                   // expected-note {{lambda expression begins here}} \
                                   // expected-note {{capture 'x' by value}} \
                                   // expected-note {{capture 'x' by reference}} \
                                   // expected-note {{default capture by value}} \
                                   // expected-note {{default capture by reference}}

// 9. Concise lambdas with disallowed specifiers are rejected by parsing
auto l6 = () mutable => 42; // expected-error {{expected expression}}
auto l7 = () constexpr => 42; // expected-error {{expected expression}}
auto l8 = () noexcept => 42; // expected-error {{expected expression}}
