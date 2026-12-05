// Copyright (c) 2026 Michael Carlie
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#include <VulkanEngine/GLFWWindow.h>
#include <VulkanEngine/OBJMesh.h>
#include <VulkanEngine/Scene.h>
#include <VulkanEngine/VulkanManager.h>
#include <gtest/gtest.h>

#include <array>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class EngineIntegrationTests : public ::testing::Test {
 protected:
  std::streambuf* cerr_backup;
  std::stringstream cerr_buffer;
  std::streambuf* cout_backup;
  std::stringstream cout_buffer;

  VulkanEngine::VulkanManager* vulkan_manager;
  std::shared_ptr<VulkanEngine::GLFWWindow> window;

  void SetUp() override {
    // Override cerr to read error messages.
    cerr_backup = std::cerr.rdbuf();
    std::cerr.rdbuf(cerr_buffer.rdbuf());
    cout_backup = std::cout.rdbuf();
    std::cout.rdbuf(cout_buffer.rdbuf());

    window.reset(new VulkanEngine::GLFWWindow(1280, 800, "Test Window", false));
    ASSERT_TRUE(window->initialize(true));

    vulkan_manager = &VulkanEngine::VulkanManager::getInstance();
    ASSERT_TRUE(vulkan_manager->initialize(window));
  }

  void TearDown() override {
    std::cerr.rdbuf(cerr_backup);
    std::cout.rdbuf(cout_backup);
    window.reset();
    vulkan_manager->resetInstance();
  }
};

TEST_F(EngineIntegrationTests, RenderEmptyScene) {
  std::shared_ptr<VulkanEngine::Scene> scene(new VulkanEngine::Scene({window}));

  scene->update();
  vulkan_manager->drawImage();
}

TEST_F(EngineIntegrationTests, CreateOBJMeshInvalidPath) {
  std::shared_ptr<VulkanEngine::OBJMesh> obj_mesh(new VulkanEngine::OBJMesh(
      std::filesystem::path("path"), std::filesystem::path("path")));

  ASSERT_TRUE(cerr_buffer.str().find("Provided obj path path is invalid") !=
              std::string::npos);
}

TEST_F(EngineIntegrationTests, CreateOBJMeshBunny) {
  std::shared_ptr<VulkanEngine::OBJMesh> obj_mesh(new VulkanEngine::OBJMesh(
      std::filesystem::path("./assets/bunny.obj"), std::filesystem::path("")));

  ASSERT_TRUE(cerr_buffer.str().find("Provided obj path path is invalid") ==
              std::string::npos);
}

TEST_F(EngineIntegrationTests, RenderOBJMeshBunny) {
  std::shared_ptr<VulkanEngine::OBJMesh> obj_mesh(new VulkanEngine::OBJMesh(
      std::filesystem::path("./assets/bunny.obj"), std::filesystem::path("")));

  std::shared_ptr<VulkanEngine::Scene> scene(new VulkanEngine::Scene({window}));

  auto camera = std::make_shared<VulkanEngine::Camera>(
      Eigen::Vector3f(0.0f, 0.0f, 0.1f),  // look at
      Eigen::Vector3f(0.0f, 1.0f, 0.0f),  // up vector
      0.1f,                               // z-near
      10.0f,                              // z-far
      45.0f,                              // fov
      window->getFramebufferWidth(), window->getFramebufferHeight());

  scene->addChildren({camera, obj_mesh});

  scene->update();
  vulkan_manager->drawImage();
}

TEST_F(EngineIntegrationTests, CreateOBJMeshCapsule) {
  std::shared_ptr<VulkanEngine::OBJMesh> obj_mesh(new VulkanEngine::OBJMesh(
      std::filesystem::path("./assets/capsule/capsule.obj"),
      std::filesystem::path("./assets/capsule/capsule.mtl")));

  std::shared_ptr<VulkanEngine::Scene> scene(new VulkanEngine::Scene({window}));

  auto camera = std::make_shared<VulkanEngine::Camera>(
      Eigen::Vector3f(0.0f, 0.0f, 0.1f),  // look at
      Eigen::Vector3f(0.0f, 1.0f, 0.0f),  // up vector
      0.1f,                               // z-near
      10.0f,                              // z-far
      45.0f,                              // fov
      window->getFramebufferWidth(), window->getFramebufferHeight());

  scene->addChildren({camera, obj_mesh});

  scene->update();
  vulkan_manager->drawImage();

  ASSERT_TRUE(cerr_buffer.str().find("Provided obj path path is invalid") ==
              std::string::npos);
  ASSERT_NE(cout_buffer.str().find("Loaded texture: capsule0.jpg"),
            std::string::npos);
}

TEST_F(EngineIntegrationTests, CreateOBJMeshWithPbrMaterial) {
  const std::string obj_path = "pbr_texture_test.obj";
  const std::string mtl_path = "pbr_texture_test.mtl";

  {
    std::ofstream obj_file(obj_path);
    obj_file << "mtllib pbr_texture_test.mtl\n"
                "o triangle\n"
                "v -0.5 -0.5 0\n"
                "v 0.5 -0.5 0\n"
                "v 0 0.5 0\n"
                "vt 0 0\n"
                "vt 1 0\n"
                "vt 0.5 1\n"
                "vn 0 0 1\n"
                "usemtl pbr\n"
                "f 1/1/1 2/2/1 3/3/1\n";
  }
  {
    std::ofstream mtl_file(mtl_path);
    mtl_file << "newmtl pbr\n"
                "Kd 0.8 0.2 0.1\n"
                "Ka 0.04 0.04 0.04\n"
                "Pr 0.35\n"
                "Pm 0.8\n"
                "Ke 0.1 0.0 0.0\n";
  }

  auto obj_mesh = std::make_shared<VulkanEngine::OBJMesh>(obj_path, mtl_path);
  std::vector<Eigen::Matrix4f> instance_transforms(2,
                                                   Eigen::Matrix4f::Identity());
  instance_transforms[1](0, 3) = 1.5f;
  obj_mesh->setInstanceTransforms(instance_transforms);
  auto scene = std::make_shared<VulkanEngine::Scene>(
      std::vector<std::shared_ptr<VulkanEngine::Window>>{window});
  auto camera = std::make_shared<VulkanEngine::Camera>(
      Eigen::Vector3f(0.0f, 0.0f, 0.1f), Eigen::Vector3f(0.0f, 1.0f, 0.0f),
      0.1f, 10.0f, 45.0f, window->getFramebufferWidth(),
      window->getFramebufferHeight());
  scene->addChildren({camera, obj_mesh});

  scene->update();
  vulkan_manager->drawImage();

  std::remove(obj_path.c_str());
  std::remove(mtl_path.c_str());

  ASSERT_EQ(cerr_buffer.str().find("could not compile"), std::string::npos);
}

TEST_F(EngineIntegrationTests, CreateOBJMeshWithAlphaTexture) {
  const std::string obj_path = "alpha_texture_test.obj";
  const std::string mtl_path = "alpha_texture_test.mtl";
  const std::string texture_path = "alpha_texture_test.tga";

  {
    std::ofstream obj_file(obj_path);
    obj_file << "mtllib alpha_texture_test.mtl\n"
                "o triangle\n"
                "v -0.5 -0.5 0\n"
                "v 0.5 -0.5 0\n"
                "v 0 0.5 0\n"
                "vt 0 0\n"
                "vt 1 0\n"
                "vt 0.5 1\n"
                "vn 0 0 1\n"
                "usemtl alpha\n"
                "f 1/1/1 2/2/1 3/3/1\n";
  }
  {
    std::ofstream mtl_file(mtl_path);
    mtl_file << "newmtl alpha\n"
                "Ns 5000\n"
                "Ni 1.2\n"
                "Tf 0.03 0.05 0.04\n"
                "illum 7\n"
                "Ka 0 0 0\n"
                "Kd 0 0 0\n"
                "Ks 0.4 0.4 0.4\n"
                "map_Kd alpha_texture_test.tga\n"
                "map_d alpha_texture_test.tga\n";
  }
  {
    const std::array<unsigned char, 34> tga = {
        0,   0,   2,   0,   0,   0,   0,   0,   0,   0,   0,   0,
        2,   0,   2,   0,   32,  8,   255, 255, 255, 128, 255, 255,
        255, 128, 255, 255, 255, 128, 255, 255, 255, 128};
    std::ofstream texture_file(texture_path, std::ios::binary);
    texture_file.write(reinterpret_cast<const char*>(tga.data()), tga.size());
  }

  auto obj_mesh = std::make_shared<VulkanEngine::OBJMesh>(obj_path, mtl_path);
  auto scene = std::make_shared<VulkanEngine::Scene>(
      std::vector<std::shared_ptr<VulkanEngine::Window>>{window});
  auto camera = std::make_shared<VulkanEngine::Camera>(
      Eigen::Vector3f(0.0f, 0.0f, 0.1f), Eigen::Vector3f(0.0f, 1.0f, 0.0f),
      0.1f, 10.0f, 45.0f, window->getFramebufferWidth(),
      window->getFramebufferHeight());
  scene->addChildren({camera, obj_mesh});

  scene->update();
  vulkan_manager->drawImage();

  const auto output = cout_buffer.str();
  const auto loaded_texture =
      output.find("Loaded texture: alpha_texture_test.tga");
  const auto loaded_alpha_texture =
      output.find("Loaded texture: alpha_texture_test.tga", loaded_texture + 1);

  std::remove(obj_path.c_str());
  std::remove(mtl_path.c_str());
  std::remove(texture_path.c_str());

  ASSERT_NE(loaded_texture, std::string::npos) << output;
  ASSERT_NE(loaded_alpha_texture, std::string::npos) << output;
}
