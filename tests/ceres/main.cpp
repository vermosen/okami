#include <gtest/gtest.h>
#include <ceres/ceres.h>
#include <glog/logging.h>

// Simple cost function for Ceres: f(x) = 0.5 * (10 - x)^2
// The minimum is at x = 10
struct SimpleCostFunctor {
    template <typename T>
    bool operator()(const T* const x, T* residual) const {
        residual[0] = 10.0 - x[0];
        return true;
    }
};

// Test basic Ceres optimization
TEST(CeresTest, SimpleOptimization) {
    // Initial value
    double x = 5.0;
    
    // Build the problem
    ceres::Problem problem;
    
    // Set up the cost function (using automatic differentiation)
    ceres::CostFunction* cost_function =
        new ceres::AutoDiffCostFunction<SimpleCostFunctor, 1, 1>(new SimpleCostFunctor);
    
    problem.AddResidualBlock(cost_function, nullptr, &x);
    
    // Run the solver
    ceres::Solver::Options options;
    options.minimizer_progress_to_stdout = false;
    options.logging_type = ceres::SILENT;
    options.linear_solver_type = ceres::DENSE_QR;
    
    ceres::Solver::Summary summary;
    ceres::Solve(options, &problem, &summary);
    
    // Check that optimization converged
    EXPECT_TRUE(summary.IsSolutionUsable());
    EXPECT_EQ(summary.termination_type, ceres::CONVERGENCE);
    
    // Check that x converged to 10.0
    EXPECT_NEAR(x, 10.0, 1e-6);
}

// Test Ceres with a quadratic function: f(x) = (x - 3)^2
struct QuadraticCostFunctor {
    template <typename T>
    bool operator()(const T* const x, T* residual) const {
        residual[0] = x[0] - T(3.0);
        return true;
    }
};

TEST(CeresTest, QuadraticOptimization) {
    double x = 0.0;
    
    ceres::Problem problem;
    ceres::CostFunction* cost_function =
        new ceres::AutoDiffCostFunction<QuadraticCostFunctor, 1, 1>(new QuadraticCostFunctor);
    
    problem.AddResidualBlock(cost_function, nullptr, &x);
    
    ceres::Solver::Options options;
    options.minimizer_progress_to_stdout = false;
    options.logging_type = ceres::SILENT;
    
    ceres::Solver::Summary summary;
    ceres::Solve(options, &problem, &summary);
    
    EXPECT_TRUE(summary.IsSolutionUsable());
    EXPECT_NEAR(x, 3.0, 1e-6);
}

// Test curve fitting with multiple data points
// Fit y = a*x + b to some noisy data
struct LinearRegressionCostFunctor {
    LinearRegressionCostFunctor(double x, double y) : x_(x), y_(y) {}
    
    template <typename T>
    bool operator()(const T* const a, const T* const b, T* residual) const {
        residual[0] = y_ - (a[0] * x_ + b[0]);
        return true;
    }
    
private:
    const double x_;
    const double y_;
};

TEST(CeresTest, LinearRegression) {
    // True parameters: y = 2*x + 1
    // Generate some noisy data
    const int kNumPoints = 10;
    double x_data[kNumPoints] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    double y_data[kNumPoints] = {1.1, 2.9, 5.2, 7.0, 8.9, 11.1, 13.0, 14.8, 17.1, 19.0};
    
    // Initial guess
    double a = 0.0;  // slope
    double b = 0.0;  // intercept
    
    ceres::Problem problem;
    
    // Add residual blocks for each data point
    for (int i = 0; i < kNumPoints; ++i) {
        ceres::CostFunction* cost_function =
            new ceres::AutoDiffCostFunction<LinearRegressionCostFunctor, 1, 1, 1>(
                new LinearRegressionCostFunctor(x_data[i], y_data[i]));
        problem.AddResidualBlock(cost_function, nullptr, &a, &b);
    }
    
    ceres::Solver::Options options;
    options.minimizer_progress_to_stdout = false;
    options.logging_type = ceres::SILENT;
    options.linear_solver_type = ceres::DENSE_QR;
    
    ceres::Solver::Summary summary;
    ceres::Solve(options, &problem, &summary);
    
    EXPECT_TRUE(summary.IsSolutionUsable());
    
    // Check that we recovered approximately the true parameters
    EXPECT_NEAR(a, 2.0, 0.1);  // slope should be close to 2
    EXPECT_NEAR(b, 1.0, 0.5);  // intercept should be close to 1
}

// Test that Ceres can handle bounds
TEST(CeresTest, BoundedOptimization) {
    double x = 0.0;
    
    ceres::Problem problem;
    ceres::CostFunction* cost_function =
        new ceres::AutoDiffCostFunction<SimpleCostFunctor, 1, 1>(new SimpleCostFunctor);
    
    problem.AddResidualBlock(cost_function, nullptr, &x);
    
    // Add bounds: x must be between 0 and 5
    problem.SetParameterLowerBound(&x, 0, 0.0);
    problem.SetParameterUpperBound(&x, 0, 5.0);
    
    ceres::Solver::Options options;
    options.minimizer_progress_to_stdout = false;
    options.logging_type = ceres::SILENT;
    
    ceres::Solver::Summary summary;
    ceres::Solve(options, &problem, &summary);
    
    EXPECT_TRUE(summary.IsSolutionUsable());
    
    // Since the true minimum is at x=10 but we bounded it to [0,5],
    // the solution should be at the upper bound
    EXPECT_NEAR(x, 5.0, 1e-6);
    EXPECT_GE(x, 0.0);
    EXPECT_LE(x, 5.0);
}