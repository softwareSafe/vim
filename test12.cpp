// 继承类成员
extern "C" {
extern void free(void *p);
}

class Base {
 public:
  int i;
  int array[3];
  int *q;
};
class Child : public Base {
 public:
  int array_child[4];
  int j;
};

void test12_0() {
  Base b;
  Child child;
  free(b.array);            // required
  free(child.array);        // required
  free(child.array_child);  // required
  free(b.q);                // not required
  free(child.q);            // not required
}

void test12_1() {
  Base b;
  free(b.array);  // required
}

void test12_2() {
  Child child;
  free(child.array);  // required
}

void test12_3() {
  Child child;
  free(child.array_child);  // required // 有无 option 均报
}

void test12_4() {
  Base b;
  free(b.q);  // not required
}

void test12_5() {
  Child child;
  free(child.q);  // not required
}

// 判断基类成员变量 private 是否有影响
class Base1 {
 private:
  int i;
  int array[3];
  int *q;
};
class Child1 : public Base1 {
 public:
  int array_child[4];
  int j;
};

void test12_6() {
  Child1 child1;
  free(child1.array_child);  // required // 有无 option 均报
}

class Base2 {};
class Child2 : public Base2 {
 public:
  int array_child[4];
  int j;
};

void test12_7() {
  Child2 child2;
  free(child2.array_child);  // required // 有无 option 均报
}
