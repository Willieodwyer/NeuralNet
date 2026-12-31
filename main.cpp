#include <iostream>
#include <vector>
#include <cassert>

double neuron_calc(std::vector<double> inputs, std::vector<double> weights, double bias)
{
  if (inputs.size() != weights.size())
  {
    assert(false);
    return 0;
  }

  double sum = 0.0;
  for (int i = 0; i < inputs.size(); ++i)
  {
    sum += inputs[i] * weights[i];
  }

  sum += bias;

  if (sum < 0)
    return 0;

  return sum;
}

int main()
{
  std::vector<double> inputs = {1.0, 2.0};
  
  double neuron1_val = neuron_calc(inputs, {1.0, 2.0}, 1);
  double neuron2_val = neuron_calc(inputs, {1.0, 2.0}, 1);
  double neuron3_val = neuron_calc(inputs, {0.0, 5.0}, -3);

  auto result = neuron1_val + neuron2_val + neuron3_val;
  std::cout << "Result: " << result << std::endl;
}
