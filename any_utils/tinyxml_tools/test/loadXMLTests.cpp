/*!
 * @file     loadXMLTests.cpp
 * @author   Gabriel Hottiger
 * @date     Jan, 2018
 * @brief
 */

#include "tinyxml_tools/tinyxml_tools.hpp"

#include <Eigen/Core>

#include <gtest/gtest.h>

#include <array>
#include <exception>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

struct LoadXMLFixture : public ::testing::Test
{
  LoadXMLFixture() : xmlDocument_(), xmlDocumentHandle_(&xmlDocument_)
  {
    if (!xmlDocument_.LoadFile("xml_files/Generated.xml"))
    {
      throw std::exception();
    }
  }
  //! XML document (see xmlDocumentHandle_)
  TiXmlDocument xmlDocument_;

  //! document handle to access the parameters
  TiXmlHandle xmlDocumentHandle_;
};

TEST_F(LoadXMLFixture, loadPrimitiveTypes)
{  // NOLINT
  // Get handle
  TiXmlHandle math_constants_handle(xmlDocumentHandle_);
  ASSERT_TRUE(tinyxml_tools::getChildHandle(math_constants_handle, xmlDocumentHandle_, "Root/Math/Constants"));

  // Get double
  double pi = 0.0;
  ASSERT_TRUE(tinyxml_tools::loadParameter(pi, math_constants_handle, "pi", 0.0));
  ASSERT_EQ(pi, 3.1415);

  // Get int
  int ten = 0;
  ASSERT_TRUE(tinyxml_tools::loadParameter(ten, math_constants_handle, "ten", 0));
  ASSERT_EQ(ten, 10);
}

TEST_F(LoadXMLFixture, loadSTLContainers)
{  // NOLINT
  // Get handle
  TiXmlHandle stl_handle(xmlDocumentHandle_);
  ASSERT_TRUE(tinyxml_tools::getChildHandle(stl_handle, xmlDocumentHandle_, "Root/STL"));

  // Get std vector
  std::vector<std::string> fruits_vector(3);
  ASSERT_TRUE(tinyxml_tools::loadParameter("Vector", fruits_vector, stl_handle, { "Apple", "Banana", "Citron" }));
  ASSERT_EQ(fruits_vector[0], "ap");
  ASSERT_EQ(fruits_vector[1], "ba");
  ASSERT_EQ(fruits_vector[2], "ci");

  // Get std array
  std::array<double, 4> double_array{};
  ASSERT_TRUE(tinyxml_tools::loadParameter("Array", double_array, stl_handle));
  ASSERT_EQ(double_array[0], 3.33);
  ASSERT_EQ(double_array[1], 6.66);
  ASSERT_EQ(double_array[2], 7.77);
  ASSERT_EQ(double_array[3], 8.88);

  // Get std array
  std::pair<int, std::string> int_string_pair{};
  ASSERT_TRUE(tinyxml_tools::loadParameter("Pair", int_string_pair, stl_handle));
  ASSERT_EQ(int_string_pair.first, 5);
  ASSERT_EQ(int_string_pair.second, "five");
}

TEST_F(LoadXMLFixture, loadEigen)
{  // NOLINT
  // Get eigen vector
  Eigen::Vector3d xyz_vector;
  Eigen::Vector3d xyz_vector_des(1.0, 2.0, 3.0);
  ASSERT_TRUE(
      tinyxml_tools::loadParameter("Root/Eigen/Vectors/XYZ", xyz_vector, xmlDocumentHandle_, { "x", "y", "z" }));
  ASSERT_TRUE(xyz_vector.isApprox(xyz_vector_des));

  // Get eigen vector
  Eigen::VectorXf xf_vector(2);
  Eigen::VectorXf xf_vector_des(2);
  xf_vector_des << 2.71, 3.14;
  ASSERT_TRUE(tinyxml_tools::loadParameter("Root/Eigen/Vectors/Dynamic", xf_vector, xmlDocumentHandle_));
  ASSERT_TRUE(xf_vector.isApprox(xf_vector_des));

  Eigen::Matrix3d matrix3_fixed;
  Eigen::Matrix3d matrix3_fixed_des;
  matrix3_fixed_des << 1.0, 2.3, 4.6,  // clang-format off
                     5.2, 1.9, 1.2,
                     2.7, 6.3, 4.3;  // clang-format on
  ASSERT_TRUE(tinyxml_tools::loadParameter("Root/Eigen/Matrices/Fixed", matrix3_fixed, xmlDocumentHandle_));
  ASSERT_TRUE(matrix3_fixed.isApprox(matrix3_fixed_des));

  Eigen::MatrixXi matrix22_dynamic(2, 2);
  Eigen::MatrixXi matrix22_dynamic_des(2, 2);
  matrix22_dynamic_des << 15, 30,  // clang-format off
                        45, 60;  // clang-format on
  ASSERT_TRUE(tinyxml_tools::loadParameter("Root/Eigen/Matrices/Dynamic", matrix22_dynamic, xmlDocumentHandle_,
                                           { "v15", "v30", "v45", "v60" }));
  ASSERT_TRUE(matrix22_dynamic.isApprox(matrix22_dynamic_des));
}

TEST_F(LoadXMLFixture, loadSiblings)
{  // NOLINT
  // Get handle
  TiXmlHandle siblings_handle(xmlDocumentHandle_);
  ASSERT_TRUE(tinyxml_tools::getChildHandle(siblings_handle, xmlDocumentHandle_, "Root/Siblings"));

  // Get stl vector
  std::vector<float> vector;
  ASSERT_TRUE(tinyxml_tools::loadParameterSiblings("Vector/vecFloat", vector, siblings_handle, "entry"));
  ASSERT_EQ(vector.at(0), 1.5f);
  ASSERT_EQ(vector.at(1), 3.6f);
  ASSERT_EQ(vector.at(2), 4.7f);
  ASSERT_EQ(vector.at(3), 5.6f);

  // Get stl vector
  std::array<char, 5> array{};
  ASSERT_TRUE(tinyxml_tools::loadParameterSiblings("Array/arrChar", array, siblings_handle, "char"));
  ASSERT_EQ(array[0], 'a');
  ASSERT_EQ(array[1], 'r');
  ASSERT_EQ(array[2], 'r');
  ASSERT_EQ(array[3], 'a');
  ASSERT_EQ(array[4], 'y');

  // Get std map
  std::map<std::string, int> string_int_map{};
  ASSERT_TRUE(
      tinyxml_tools::loadParameterSiblings("Map/kv", string_int_map, siblings_handle, std::make_pair("key", "value")));
  ASSERT_EQ(string_int_map.at("hello"), 5);
  ASSERT_EQ(string_int_map.at("world"), 5);
  ASSERT_EQ(string_int_map.at("!"), 1);

  // Get std unordered map
  std::unordered_map<std::string, std::string> unordered_map{};
  ASSERT_TRUE(tinyxml_tools::loadParameterSiblings("Unorderd_Map/list", unordered_map, siblings_handle));
  ASSERT_EQ(unordered_map.at("Un"), "or");
  ASSERT_EQ(unordered_map.at("de"), "re");
  ASSERT_EQ(unordered_map.at("dM"), "ap");
}
