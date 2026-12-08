# 团队 Git 日常协作与推送指南

本指南用于《数据结构课程设计（A11 + B02）》4 人小组日常协作，照着步骤复制命令即可，避免代码互相覆盖和合并冲突。

- **仓库地址**：`https://github.com/liarr23/DsCourseProject.git`
- **默认协作主分支**：`dev`（**禁止直接推送到 `main`**）

---

## 一、成员目录与分支命名对照表

| 成员 | 姓名 | A11 专属目录 | A11 个人分支 | B02 个人分支 |
| :---: | :---: | :--- | :--- | :--- |
| Member 1（组长） | 谢哲贤 | `A11_DomainManager/member1_tree/` | `feat/a11-m1` | `feat/b02-m1` |
| Member 2 | 邓承毓 | `A11_DomainManager/member2_query/` | `feat/a11-m2` | `feat/b02-m2` |
| Member 3 | 邹国鹏 | `A11_DomainManager/member3_io_valid/` | `feat/a11-m3` | `feat/b02-m3` |
| Member 4 | 何丞锐 | `A11_DomainManager/member4_ui_app/` | `feat/a11-m4` | `feat/b02-m4` |

> **协作铁律**：
> 1. **只改自己文件夹**下的代码与个人验收测试程序，不要修改别人文件夹。
> 2. `common/` 中的公共接口契约由组长统一修改，需要改接口先在群里说。
> 3. **禁止提交**编译产物（`.exe`/`.obj`/`build/`）、无用库文件（`.lib`/`.dll`/`.a`）和 IDE 缓存。

---

## 二、首次上手（只需要做一次）

1. **配置个人 Git 信息**（如果之前没配过）：
   ```powershell
   git config --global user.name "你的名字或GitHub用户名"
   git config --global user.email "你的GitHub邮箱"
   ```

2. **克隆仓库并切换到 `dev` 分支**：
   ```powershell
   git clone https://github.com/liarr23/DsCourseProject.git
   cd DsCourseProject
   git checkout dev
   ```

3. **切出自己的个人开发分支**（下面以 Member 2 做 A11 为例，大家换成自己的分支名）：
   ```powershell
   git checkout -b feat/a11-m2
   ```

---

## 三、日常开发与推送流程（每次写完代码照做）

### 第 1 步：开工前先同步最新 `dev`
确保拿到组长最新更新的 `common/` 公共契约和队友进展：
```powershell
git checkout dev
git pull origin dev
git checkout feat/a11-m2
git merge dev
```

### 第 2 步：在自己的目录写代码 & 跑通个人测试
- 仅修改自己对应的 `memberX_*` 目录。
- 确保自己的模块和个人独立验收程序能正常编译运行。

### 第 3 步：检查改动并提交
提交前**务必先 `git status`** 确认没有误改别人文件或夹带编译垃圾：
```powershell
git status
git add .
git commit -m "feat(A11): 简述你本次完成了什么功能"
```
> **提交信息前缀约定**：
> - `feat(A11): ...` / `feat(B02): ...` 新增功能
> - `fix(A11): ...` / `fix(B02): ...` 修复 Bug
> - `test(A11): ...` / `test(B02): ...` 补充测试用例或个人验收程序
> - `docs: ...` 更新文档

### 第 4 步：推送自己的个人分支到 GitHub
```powershell
git push -u origin feat/a11-m2
```
（以后同一分支再推，直接 `git push` 即可。）

### 第 5 步：在 GitHub 发起 Pull Request（PR）合并到 `dev`
1. 打开仓库网页 `https://github.com/liarr23/DsCourseProject`。
2. 点击 **Pull requests -> New pull request**。
3. 核对分支方向：**`base: dev` ← `compare: feat/a11-m2`**（⚠️ 千万别选成 `main`）。
4. 填写本次改动说明并创建 PR，在群里 `@组长` 审核后点 **Merge** 合并。

---

## 四、常见问题速查

1. **推送时提示 `rejected (fetch first)`**
   - 说明远端同名分支有新提交，先执行 `git pull origin 你的分支名`，再 `git push`。
2. **不小心在 `dev` 或 `main` 上直接写了代码（还没提交）**
   - 直接切到自己的分支即可把改动带过去：
     ```powershell
     git checkout feat/a11-m2
     ```
3. **发现自己误改了别人的文件（还没提交）**
   - 用下面命令还原单个误改文件：
     ```powershell
     git checkout -- 误改的文件路径
     ```
4. **不确定当前在哪个分支**
   - 随时运行 `git branch`（带 `*` 号的就是当前分支）。
