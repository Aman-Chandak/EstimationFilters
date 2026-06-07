#include <vector>
#include <iostream>

/*
* This is the simple implementation of g-h filter. It takes the following parameters:
* - @params initial_estimate: The initial estimate of the state
* - @params measurements: A vector of measurements
* - @params initial_gain_rate: The initial gain rate
* - @params gain_scale: The scale for updating the gain rate
* - @params weight_scale: The scale for updating the estimate
* - @params time_step: The time step for the filter (default is 1.0)
* The function returns a vector of estimates corresponding to each measurement.
*/

std::vector<double> estimates(
    double initial_estimate, 
    const std::vector<double>& measurements, 
    double initial_gain_rate, 
    double gain_scale, 
    double weight_scale,
    double time_step = 1.0)
    {
	double predict = initial_estimate;
    double gain_rate = initial_gain_rate;
    double residual;
    double weight;
	std::vector<double> estimates;
	for (const auto& z: measurements){
		predict = predict + gain_rate*time_step;
		residual = z - predict;
		weight = predict + weight_scale*residual;
		gain_rate = gain_rate + (gain_scale*residual)/time_step;
		estimates.push_back(weight);
	}
	
    return estimates;
}

int main() {
    // Example usage
    double initial_estimate = 0.0;
    std::vector<double> measurements = {1.0, 2.0, 3.0, 4.0, 5.0};
    double initial_gain_rate = 0.1;
    double gain_scale = 0.1;
    double weight_scale = 0.9;
    double time_step = 1.0;
    
    std::cout<<"Running g-h filter with the following parameters:"<<std::endl;
    std::cout<<"Initial Estimate: "<<initial_estimate<<std::endl;
    std::cout<<"Measurements: ";    for (const auto& measurement : measurements) {
        std::cout << measurement << " ";    }
    std::cout << std::endl;
    std::cout<<"Initial Gain Rate: "<<initial_gain_rate<<std::endl;
    std::cout<<"Gain Scale: "<<gain_scale<<std::endl;
    std::cout<<"Weight Scale: "<<weight_scale<<std::endl;
    std::cout<<"Time Step: "<<time_step<<std::endl;
    auto estimate = estimates(initial_estimate, measurements, initial_gain_rate, gain_scale, weight_scale, time_step);
    std::cout<<"Estimates: ";
    for (const auto& estimate : estimate) {
        std::cout << estimate << " ";
    }
    std::cout << std::endl;
    return 0;
}