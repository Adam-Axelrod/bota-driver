#include <rokubimini/calibration/ForceTorqueCalibration.hpp>

namespace rokubimini {
    namespace calibration {
        /*!
         * Initialize calibration process.
         */
        ForceTorqueCalibration::ForceTorqueCalibration() {
            MELO_INFO("[rokubimini][ForceTorqueCalibration][constructor]")
        }

        ForceTorqueCalibration::~ForceTorqueCalibration() {}

        /*!
         * Add measurements to the calibration process as one data point for the LS estimate.
         * @param acc           IMU reading of the EE linear acceleration in the EE frame as Eigen::Vector3d
         * @param gravity       Direction of gravity [0, 0, -9.81] expressed in the EE frame as Eigen::Vector3d
         * @param angVel        IMU reading of the EE angular velocity in the EE frame as Eigen::Vector3d
         * @param angAcc        Angular acceleration of the EE expressed in the EE frame as Eigen::Vector3d
         * @param ftRaw         F/T sensor readings in EE frame as Eigen::VectorXd (size must be equal 6)
         */
        void ForceTorqueCalibration::addMeasurement(Eigen::Vector3d acc,
                                                    Eigen::Vector3d gravity,
                                                    Eigen::Vector3d angVel,
                                                    Eigen::Vector3d angAcc,
                                                    Eigen::VectorXd ftRaw) {
            numMeasurements_++;

            // From measurements, create measurement matrix as data point for LS
            Eigen::MatrixXd H = createMeasurementMat(acc, gravity, angVel, angAcc);

            // Add data point
            if (numMeasurements_ == 1) {
                measurementMat_ = H;
                ftReadings_ = ftRaw;
            } else {
                Eigen::MatrixXd H_temp = measurementMat_;
                Eigen::VectorXd Z_temp = ftReadings_;

                measurementMat_.resize(numMeasurements_ * 6, 10);
                ftReadings_.resize(numMeasurements_ * 6);

                measurementMat_.topRows((numMeasurements_ - 1) * 6) = H_temp;
                ftReadings_.topRows((numMeasurements_ - 1) * 6) = Z_temp;

                measurementMat_.bottomRows(6) = H;
                ftReadings_.bottomRows(6) = ftRaw;
            }
        }

        /*!
         * Creates a date point which gets added to the measurement matrix for the LS estimate.
         * @param acc           Linear acceleration passed to addMeasurement()
         * @param gravity       Direction of gravity passed to addMeasurement()
         * @param angVel        Angular velocity passed to addMeasurement()
         * @param angAcc        Angular acceleration passed to addMeasurement()
         * @return          Data point for measurement matrix for the LS estimate as a Eigen::MatrixXd of size (6, 10)
         */
        Eigen::MatrixXd ForceTorqueCalibration::createMeasurementMat(Eigen::Vector3d acc,
                                                                     Eigen::Vector3d gravity,
                                                                     Eigen::Vector3d angVel,
                                                                     Eigen::Vector3d angAcc) {
            Eigen::MatrixXd H = Eigen::Matrix<double, 6, 10>::Zero();

            // Initialize skew symmetric matrices
            Eigen::Matrix3d angVelSkew = skewMatrix(angVel);
            Eigen::Matrix3d angAccSkew = skewMatrix(angAcc);
            Eigen::Matrix3d accSkew = skewMatrix(gravity - acc);
            Eigen::Matrix3d angPow2 = angVelSkew * angVelSkew;

            // Create identity matrix for the offsets
            for (int i = 0; i < 6; i++)
                H(i, i + 4) = 1.0;

            // Look at paper "RIGID BODY LOAD IDENTIFICATION FOR MANIPULATORS" for an explanation
            H.col(0).head(3) << (acc - gravity);

            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    H(i, j + 1) = angPow2(i, j) + angAccSkew(i, j);
                    H(i + 3, j + 1) = accSkew(i, j);
                }
            }

            return H;
        }

        /*!
         * Creates a skew matrix as an equivalent to a cross product.
         * @param inVec         Vector of which the skew matrix is created as Eigen::Vector3d
         * @return          Skew matrix as a Eigen::Matrix3d
         */
        Eigen::Matrix3d ForceTorqueCalibration::skewMatrix(Eigen::Vector3d inVec) {
            Eigen::Matrix3d skewMat = Eigen::Matrix<double, 3, 3>::Zero();

            skewMat(0, 1) = -inVec[2];
            skewMat(0, 2) = inVec[1];
            skewMat(1, 2) = -inVec[0];

            skewMat(1, 0) = inVec[2];
            skewMat(2, 0) = -inVec[1];
            skewMat(2, 1) = inVec[0];

            return skewMat;
        }

        /*!
         * Execute LS estimation based on the data points of the measurement matrix and F/T sensor readings.
         * @return          Vector of estimated calibration parameters as Eigen::VectorXd of size 10
         */
        Eigen::VectorXd ForceTorqueCalibration::getCalibParams() {
            MELO_INFO("[rokubimini::ForceTorqueCalibration][getCalibParams] solve LS problem")
            Eigen::VectorXd calibParams = Eigen::VectorXd::Zero(6);

            calibParams = measurementMat_.bdcSvd(Eigen::ComputeThinU | Eigen::ComputeThinV).solve(ftReadings_);

            return calibParams;
        }

        /*!
         * Reset all gathered data.
         */
        void ForceTorqueCalibration::resetCalibration() {
            MELO_INFO("[rokubimini::ForceTorqueCalibration][resetCalibration]")
            numMeasurements_ = 0;
        }
    }
}
