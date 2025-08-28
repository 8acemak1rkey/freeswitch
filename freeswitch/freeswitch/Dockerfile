# 基础镜像：必须与编译环境版本一致（CentOS 7.9）
FROM centos:7.9.2009

# 切换到CentOS 7归档仓库
RUN sed -i 's/mirrorlist/#mirrorlist/g' /etc/yum.repos.d/CentOS-* && \
    sed -i 's|#baseurl=http://mirror.centos.org|baseurl=http://vault.centos.org|g' /etc/yum.repos.d/CentOS-*
# 安装运行时依赖库（FreeSWITCH运行必需）
RUN yum update -y && \
    yum install -y \
        # 已有的基础依赖（保留）
        libsrtp libopus libogg libvorbis sqlite libcurl openssl \
        libedit jansson pcre lua libuuid zlib which \
        # 新增缺失的依赖（根据上表）
        unixODBC \          
        postgresql-libs \   
        freetype \          
        speex \             
        libpng15 \          
    && yum clean all && rm -rf /var/cache/yum/*


# 创建专用运行用户（安全最佳实践）
RUN groupadd -r freeswitch && \
    useradd -r -g freeswitch -d /usr/local/freeswitch -s /sbin/nologin freeswitch

# 复制虚拟机中的FreeSWITCH到镜像（构建前需按步骤3准备）
COPY ./freeswitch /usr/local/freeswitch

# 检查动态链接库完整性（防止缺失依赖）
RUN echo "检查缺失的系统库..." && \
    ldd /usr/local/freeswitch/bin/freeswitch | grep "not found" && \
    echo "错误：发现缺失的依赖库！" && exit 1 || true

# 设置文件权限
RUN chown -R freeswitch:freeswitch /usr/local/freeswitch && \
    chmod -R 750 /usr/local/freeswitch && \
    chmod +x /usr/local/freeswitch/bin/*

# 配置环境变量
ENV PATH="/usr/local/freeswitch/bin:${PATH}" \
    LD_LIBRARY_PATH="/usr/local/freeswitch/lib:${LD_LIBRARY_PATH}" \
    FREESWITCH_HOME="/usr/local/freeswitch"

# 暴露SIP和管理端口
EXPOSE 5060/tcp 5060/udp \
       5080/tcp 5080/udp \
       8021/tcp  

# 持久化配置和日志目录（可选但推荐）
VOLUME ["/usr/local/freeswitch/conf", "/usr/local/freeswitch/log"]

# 健康检查
HEALTHCHECK --interval=30s --timeout=10s --start-period=60s --retries=3 \
    CMD fs_cli -x "status" > /dev/null 2>&1 || exit 1

# 启动FreeSWITCH
USER freeswitch
WORKDIR /usr/local/freeswitch
CMD ["freeswitch", "-c", "-nonat"]  # -c前台运行，-nonat禁用NAT检测（容器环境推荐）
