# GitHub Upload Guide

This guide explains how to upload the PlanMaster OOP project to GitHub.

## 1. Final Files to Upload

Your GitHub repository should include:

- `PlanMaster.cpp`
- `README.md`
- `.gitignore`
- `GITHUB_UPLOAD_GUIDE.md`

Do not upload generated runtime data files such as:

- `UsersData.txt`
- `Total Account #.txt`
- `total_tasks.txt`
- Any account-number file like `1234567890.txt`
- Any `.exe` file

These are already handled in `.gitignore`.

## 2. Open Terminal in Project Folder

In PowerShell, go to the project folder:

```powershell
cd "C:\Users\Dubai Tech\OneDrive\Documents\University work\Coding\smester 2\OOP Project incomplete\final project"
```

## 3. Initialize Git

Run this command only once:

```powershell
git init
```

## 4. Check Files

```powershell
git status
```

You should see files like:

- `.gitignore`
- `GITHUB_UPLOAD_GUIDE.md`
- `README.md`
- `PlanMaster.cpp`

## 5. Add Files

```powershell
git add .
```

## 6. Create First Commit

```powershell
git commit -m "Initial commit: add PlanMaster OOP project"
```

## 7. Create Repository on GitHub

1. Open GitHub.
2. Click `New repository`.
3. Enter a repository name, for example:
   - `PlanMaster-OOP-Project`
   - `Cpp-Task-Management-System`
4. Keep it public or private based on your requirement.
5. Do not add another README from GitHub because this project already has one.
6. Click `Create repository`.

## 8. Connect Local Folder With GitHub

GitHub will show a repository URL. It will look like this:

```text
https://github.com/your-username/PlanMaster-OOP-Project.git
```

Use your actual URL in this command:

```powershell
git remote add origin https://github.com/your-username/PlanMaster-OOP-Project.git
```

## 9. Rename Branch to main

```powershell
git branch -M main
```

## 10. Upload Project

```powershell
git push -u origin main
```

If GitHub asks for login, use your GitHub account. If password login does not work, GitHub may require a Personal Access Token.

## 11. After Upload

Open your GitHub repository in the browser and confirm these files are visible:

- `PlanMaster.cpp`
- `README.md`
- `.gitignore`
- `GITHUB_UPLOAD_GUIDE.md`

## 12. Recommended Description for GitHub

You can use this repository description:

```text
A console-based C++ OOP task management system with signup, signin, task CRUD operations, validation, and file handling.
```

## 13. Recommended README Topics

Add these topics/tags on GitHub:

- `cpp`
- `oop`
- `task-manager`
- `file-handling`
- `console-application`
- `university-project`

## 14. Submission Note

Before submitting the project link, compile it once:

```powershell
g++ PlanMaster.cpp -std=c++17 -Wall -Wextra -pedantic -o PlanMaster.exe
```

Then run:

```powershell
.\PlanMaster.exe
```

If it opens the menu successfully, the project is ready for GitHub submission.
