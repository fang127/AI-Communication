from conan import ConanFile
from conan.tools.cmake import cmake_layout


class AgentCommunicationConan(ConanFile):
    name = "agent-communication-rpc"
    version = "1.0.0"
    package_type = "application"

    settings = "os", "arch", "compiler", "build_type"
    generators = "CMakeDeps", "CMakeToolchain"

    # 依赖版本优先选择项目当前已验证或 ConanCenter 当前可用的稳定版本。
    default_options = {
        "grpc/*:codegen": True,
        "grpc/*:cpp_plugin": True,
        "grpc/*:shared": False,
        "protobuf/*:shared": False,
        "libcurl/*:shared": False,
        "jsoncpp/*:shared": False,
        "gtest/*:shared": False,
        "hiredis/*:shared": False,
        "hiredis/*:with_ssl": False,
        "libuuid/*:shared": False,
    }

    def requirements(self):
        self.requires("grpc/1.54.3")
        self.requires("protobuf/3.21.12", override=True)
        self.requires("libcurl/8.20.0")
        self.requires("jsoncpp/1.9.6")
        self.requires("nlohmann_json/3.12.0")
        self.requires("gtest/1.17.0")
        self.requires("rapidcheck/cci.20231215")
        self.requires("hiredis/1.3.0")
        self.requires("libuuid/1.0.3")

    def layout(self):
        cmake_layout(self)
