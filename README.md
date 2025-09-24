
# 技术栈：

jQuery + Node.js + formidable

# 该文件服务器的主要功能:

## 1. 上传文件：  

多文件上传  
文件上传大小限制  
控制是否覆盖同名文件  
上传等待提示  


## 2. 显示文件：

显示文件总数

显示文件名、文件大小、修改时间

可以按照文件名、文件大小、修改时间对文件排序显示

## 3. 下载文件

## 4. 删除文件

## 5. 身份验证

## 6. 权限控制：

身份验证失败或没有验证只能得到public目录下的文件, 即使有下载地址也无法下载文件

## 7. 视频、音乐在线播放

## 8. 图片在线查看、文本在线编辑

## 9. 登录信息（包含IP地址）保存到日志文件



# 项目目录结构：

```
文件服务器
|-- config
    |-- config.js
|-- control
    |-- control.js
|-- log
    |-- login_info.log
|-- node_modules
|-- public
    |-- css
        |-- index.css
    |-- js
        |-- jq.js
    |-- editText.html
    |-- playMusic.html
    |-- playVideo.html
    |-- verify.html
|-- uploads
	|-- privateFile
	|-- publicFile
|-- app.js
|-- index.html
|-- package.json
```





1. config.js

   该文档主要用于对前端代码的参数设计，包含有系统登录的账号密码，运行端口，日志文件，文件目录等。

2. control.js

   负责主要具体功能的实现：

   ​	（1）账号密码验证

   ​	（2）cookie验证

   ​	（3）读取文件

   ​	（4）上传文件

   ​	（5）删除文件

   ​	（6）修改文本文件

3. app.js 

   项目的入口文件，创建服务并且监听端口，收到请求后就调用control.js 下对应的函数处理请求。

4. package.json

   项目所使用的依赖包，主要包含依赖包的版本等相关信息。

5. login_info.log

   登录日志文件，包含登录时间，ip地址，用户等相关信息。

6. index.html

   主页面的布局设计，和相关函数的调用。

7. node_module

   项目所使用的node模块工具包。

8. uploads

   项目服务器文件保存路径，其中含两个子文件夹：privateFile用于存取上传文件时产生的加密文件，publicFile用于保存经过服务器上传的文件。

9. public

   该文件夹下主要包含三个文件夹：css文件夹，js文件夹，html文件夹，用于前端页面的设计和部分功能的实现和函数调用等功能。其中html文件夹中包含了音乐在线播放页面、视频在线播放页面、文本在线编辑页面



