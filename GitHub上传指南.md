# 把项目上传到 GitHub 指南

## Step 1：安装 Git

1. 访问 https://git-scm.com/download/win
2. 下载会自动开始，双击安装
3. 一路 **Next** 即可（保持默认选项）
4. 安装完成后，**重启 VS Code**

---

## Step 2：在 GitHub 上创建仓库

1. 访问 https://github.com/ （没有账号先注册）
2. 点击右上角 **+** 号 → **New repository**
3. 填写：
   - **Repository name**：`STC89C52RC-Temperature`（或你喜欢的名字）
   - **Description**：`普中51单片机 DS18B20温度显示 LCD1602`（可选）
   - **Public**（公开）或 **Private**（私有）
   - **不要勾选** "Initialize this repository with a README"
4. 点击 **Create repository**
5. 创建成功后，复制页面上的仓库地址（类似 `https://github.com/你的用户名/STC89C52RC-Temperature.git`）

---

## Step 3：在 VS Code 中上传代码

### 3.1 初始化 Git 仓库
1. VS Code 顶部菜单：**终端 → 新建终端**
2. 确保终端路径是你的项目文件夹（显示 `TempDisplay`）
3. 依次输入以下命令，每行按回车：

```bash
git init
git add .
git commit -m "first commit: DS18B20 temperature display on LCD1602"
```

### 3.2 连接 GitHub 仓库
在终端继续输入（把下面地址换成你刚才复制的）：

```bash
git remote add origin https://github.com/你的用户名/STC89C52RC-Temperature.git
```

### 3.3 推送到 GitHub
```bash
git branch -M main
git push -u origin main
```

**第一次推送时会弹出登录框**，输入你的 GitHub 用户名和密码（或 token）即可。

---

## Step 4：验证

刷新 GitHub 页面，应该能看到你的代码文件：
- `src/`（源代码目录）
- `platformio.ini`
- `README_PlatformIO.md`
- `STC-ISP烧录指南.md`
- `.gitignore`

---

## 以后更新代码的流程

修改代码后，在 VS Code 终端输入：

```bash
git add .
git commit -m "修改了什么内容"
git push
```

或者直接使用 VS Code 左侧的 **源代码管理** 图标（第三个图标，像分支一样）：
1. 输入提交信息
2. 点击 **提交**
3. 点击 **同步更改**

---

## 常见问题

### 1. 提示 "git 不是内部或外部命令"
- Git 没装好，或者装完后没重启 VS Code
- 重启电脑再试

### 2. 推送时提示权限不足
- 2021年后 GitHub 不再支持密码登录，需要创建 **Personal Access Token**
- 设置路径：GitHub → Settings → Developer settings → Personal access tokens → Tokens (classic) → Generate new token
- 权限勾选 `repo`，生成后复制 token 当作密码输入

### 3. 不想用命令行
- 装完 Git 后，VS Code 左侧会出现 **源代码管理** 图标
- 可以全部用鼠标点击完成：暂存 → 提交 → 推送
