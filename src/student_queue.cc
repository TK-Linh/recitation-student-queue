#include "student_queue.hpp"

void StudentQueue::Enqueue(const Student& student) {
  Node* n = new Node(student);
  std::cout << n->student_.GetAttendancePercentage();
  // TODO
  if (head_ == nullptr || student < head_->student_) {
    n->next_ = head_;
    head_ = n;
    return;
  }
  Node* cur = head_;
  while (cur->next_ != nullptr && cur->next_->student_ < student) {
    cur = cur->next;
  }
  n->next_ = cur->next_;
  cur->next_ = n;
  if (n->next_ == nullptr) {
    tail_ = n;
  }
}
void StudentQueue::Dequeue() {
  // TODO
  Node* cur_head = head_;
  head_ = head_->next;
  delete cur_head;
  cur_head = nullptr;
}

void CopyFrom(const StudentQueue& other) {
  Clear();
  if (other.head_ == nullptr) {
    return;
  }
  Node* new_head = new Node(other.head_->student_);
  Node* cur = new_head;
  Node* cur_other = other.head_->next_;

  while (cur_other != nullptr) {
    cur = new Node(cur_other->student_);
    tail_->next = cur;
    cur = cur->next;
    cur_other = cur_other->next;
  }
}
StudentQueue::StudentQueue(const StudentQueue& other) {
  // TODO
  CopyFrom(other);
}
StudentQueue& StudentQueue::operator=(const StudentQueue& other) {
  // TODO
  if (this != other) {
    Clear();
    CopyFrom(other);
  }
  return *this;
}
StudentQueue::~StudentQueue() { Clear(); }

void StudentQueue::Clear() {
  // TODO
  while (head_ != nullptr) {
    Node<T>* temp = head_;
    head_ = head_->next;
    delete temp;
  }
}
Student StudentQueue::Front() const {
  if (head_ == nullptr) {
    throw std::runtime_error("Queue is empty");
  }
  return head_->student_;
}
void StudentQueue::Display() const {
  Node* current = head_;
  while (current != nullptr) {
    std::cout << "--------------------------------\n";
    std::cout << "Name: " << current->student_.GetName() << '\n';
    std::cout << "GPA: " << current->student_.GetGPA() << '\n';
    std::cout << "Attendance Percentage: "
              << current->student_.GetAttendancePercentage() << '\n';
    std::cout << "--------------------------------\n";
    std::cout << "                |                \n";
    std::cout << "                |                \n";
    std::cout << "                |                \n";
    std::cout << "                V                \n";
    current = current->next_;
  }
  std::cout << "--------------------------------\n";
  std::cout << "|            nullptr           |\n";
  std::cout << "--------------------------------\n";
}