#include <Eigen/Core>
#include <Eigen/Dense>
#include <message_logger/log/log_messages.hpp>

namespace rokubimini {
    namespace calibration {

        class ForceTorqueCalibration {
        public:
            ForceTorqueCalibration();

            ~ForceTorqueCalibration();

            void addMeasurement(Eigen::Vector3d acc,
                                Eigen::Vector3d gravity,
                                Eigen::Vector3d angVel,
                                Eigen::Vector3d angAcc,
                                Eigen::VectorXd ftRaw);

            /// Method to apply the Least Squares Algorithm to estimate the calibration parameters:
            /// the load's mass, its center of mass(multiplied by the mass to ensure linearity) and the internal force
            /// and torque sensor offsets.
            Eigen::VectorXd getCalibParams();

            void resetCalibration();

        protected:
            Eigen::MatrixXd createMeasurementMat(Eigen::Vector3d acc,
                                                 Eigen::Vector3d gravity,
                                                 Eigen::Vector3d angVel,
                                                 Eigen::Vector3d angAcc);

            Eigen::Matrix3d skewMatrix(Eigen::Vector3d inVec);

            Eigen::VectorXd ftReadings_;
            Eigen::MatrixXd measurementMat_;
            int numMeasurements_;

        };
    }
}
