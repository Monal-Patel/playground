#include <iostream>
#include <algorithm>
#include <vector>

int sequence0(int i) {
  return i*i;
}

int sequence1(int i) {
  return i*i*i;
}

// int compute_partial_sum (int i0, int i1, int(*sequence)(int)) {
int compute_partial_sum (int i0, int i1, const auto& sequence) {
  // std::cout << "compute_partial_sum " << i0 << " " << i1 << std::endl;

  int result=0;
  for (int i=i0; i<=i1; i++) {
    const int element = sequence(i);
    result += element;
  }

  return result;
}


struct my_seq_t
{
  int k;
  int operator()(int& i) const {
    return i*i*k;
  }
};

// passing functions to functions
int main() {

  std::cout << "--Passing functions to functions--" << std::endl;
  int k = 3;

  int sum = compute_partial_sum(0, 10, sequence0);
  std::cout << "sq0: sum " << sum << std::endl;

  sum = compute_partial_sum(0, 10, sequence1);
  std::cout << "sq1: sum " << sum << std::endl;

  my_seq_t my_seq{k};
  sum = compute_partial_sum(0, 10, my_seq);
  std::cout << "myseq (2*sq0: sum) " << sum << std::endl;

  // Lambdas
  const auto my_lambda = [k](int i) { return i*i*k; };
  sum = compute_partial_sum(0, 10, my_lambda);
  std::cout << "mylambda (2*sq0: sum) " << sum << std::endl;

  // ()[]()

  std::vector<double> data{1.3,1.2,5.6,1.43,8.7,-1.0};
  const auto print_data = [&data]() {

    for (const auto& d : data) {
      std::cout << d << " ";
    }
    std::cout << std::endl;

  };

  print_data();

  std::sort(data.begin(),data.end(),[](const double a, const double b) {
    return a>b;
  });

  print_data();

  return 0;
}