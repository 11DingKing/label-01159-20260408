# 多阶段构建 - 支持 ARM64 和 AMD64
FROM --platform=$BUILDPLATFORM debian:bookworm-slim AS builder

# 使用阿里云镜像源解决网络问题
RUN echo "deb http://mirrors.aliyun.com/debian/ bookworm main contrib non-free non-free-firmware" > /etc/apt/sources.list && \
    echo "deb http://mirrors.aliyun.com/debian/ bookworm-updates main contrib non-free non-free-firmware" >> /etc/apt/sources.list && \
    echo "deb http://mirrors.aliyun.com/debian-security bookworm-security main contrib non-free non-free-firmware" >> /etc/apt/sources.list

# 安装构建工具
RUN apt-get update && \
    apt-get install -y --no-install-recommends \
    g++ \
    cmake \
    make \
    && rm -rf /var/lib/apt/lists/*

# 设置工作目录
WORKDIR /app

# 复制源代码
COPY CMakeLists.txt .
COPY include/ include/
COPY src/ src/
COPY tests/ tests/
COPY data/ data/

# 构建项目（包含测试）
RUN mkdir build && cd build && \
    cmake .. -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTS=ON && \
    make -j$(nproc)

# 运行测试（构建时自动验证）
RUN echo "========== 运行单元测试 ==========" && \
    cd build && ./bin/traffic_tests && \
    echo "========== 测试通过 =========="

# 运行阶段 - 最小化镜像
FROM --platform=$TARGETPLATFORM debian:bookworm-slim

# 设置环境变量支持UTF-8（不需要安装额外包）
ENV LANG=C.UTF-8
ENV LC_ALL=C.UTF-8

WORKDIR /app

# 从构建阶段复制可执行文件和数据
COPY --from=builder /app/build/bin/traffic_consultation .
COPY --from=builder /app/build/bin/traffic_tests .
COPY --from=builder /app/data/ data/

# 创建数据和日志目录
RUN mkdir -p data logs

# 默认运行主程序
CMD ["./traffic_consultation"]
