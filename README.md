## [https://github.com/ca2/documentation](https://github.com/ca2/documentation)

<div align="center">

  <img src="https://github.com/ca2/app/blob/basis/acme/ca2-4c-128.png" alt="logo" width="200" height="auto" />
  &nbsp;<br>
  <h1>ca2 Framework<br><br>🌌🌍The future is here!!<br>&nbsp;</h1>
  <p>
    ca2 is a powerful, all-purpose, cross-platform C++ framework and library suite that enables developers to build exceptional user experiences by harnessing the full potential of the C++ language. Its flexible architecture and abstractions facilitate the rapid development and deployment of complex, performance-critical applications, empowering developers to focus on creating exceptional user experiences rather than dealing with the underlying intricacies of the C++ language and target platform. Additionally, ca2's innovative design ensures that your applications will be able to evolve and adapt as technology advances, future-proofing your investment in the development process.
  </p>
  
  
<!-- Badges -->
<p>
  <a href="https://github.com/ca2/app/graphs/contributors">
    <img src="https://img.shields.io/github/contributors/ca2/app" alt="contributors" />
  </a>
  <a href="">
    <img src="https://img.shields.io/github/last-commit/ca2/app" alt="last update" />
  </a>
  <a href="https://github.com/ca2/ca2/network/members">
    <img src="https://img.shields.io/github/forks/ca2/app" alt="forks" />
  </a>
  <a href="https://github.com/ca2/app/stargazers">
    <img src="https://img.shields.io/github/stars/ca2/app" alt="stars" />
  </a>
  <a href="https://github.com/ca2/app/issues/">
    <img src="https://img.shields.io/github/issues/ca2/app" alt="open issues" />
  </a>
  <a href="https://github.com/ca2/app/">
    <img src="https://img.shields.io/github/license/ca2/app.svg" alt="license" />
  </a>
</p>
   
<h4>
    <a href="https://github.com/ca2/app">View Demo</a>
  <span> · </span>
    <a href="https://github.com/ca2/app">Documentation</a>
  <span> · </span>
    <a href="https://github.com/ca2/app/issues/">Report Bug</a>
  <span> · </span>
    <a href="https://github.com/ca2/app/issues/">Request Feature</a>
  </h4>
</div>

<br />


<!-- Table of Contents -->
# Features

<details>
  <summary>User Interface (UI)</summary>
  <ul>
    <li>A set of tools and abstractions for building graphical user interfaces, including support for various UI elements, layout, and style.</li>
  </ul>
</details>

<details>
  <summary>Graphics</summary>
  <ul>
    <li>A library for rendering 2D and 3D graphics, including support for various image and vector formats, as well as hardware acceleration and GPU-based rendering.</li>
  </ul>
</details>

<details>
  <summary>GDI+ and Direct2D for Windows</summary>
  <ul>
    <li>Platform-specific libraries for rendering graphics on Windows, providing high-performance, hardware-accelerated rendering on Windows devices.</li>
  </ul>
</details>

<details>
  <summary>Quartz2D for macOS and iOS</summary>
  <ul>
    <li>Platform-specific libraries for rendering graphics on macOS and iOS, providing high-quality, hardware-accelerated rendering on Apple devices.</li>
  </ul>
</details>

<details>
  <summary>Cairo for any other</summary>
  <ul>
    <li>A cross-platform library for rendering vector graphics, providing support for a wide range of output devices and display technologies.</li>
  </ul>
</details>

<details>
  <summary>Image Loading/Saving</summary>
  <ul>
    <li>A library for loading and saving various image formats, including support for common image file formats, such as JPEG, PNG, and TIFF.</li>
  </ul>
</details>

<details>
  <summary>Theming</summary>
  <ul>
    <li>A set of tools and abstractions for customizing the look and feel of the UI, including support for custom colors, fonts, and styles.</li>
  </ul>
</details>

<details>
  <summary>Parallelization & Synchronization</summary>
  <ul>
    <li>A library for concurrent programming and synchronization, including support for parallel execution, thread-safe data structures, and concurrent access to shared resources.</li>
  </ul>
</details>

<details>
  <summary>Apex Message Queue</summary>
  <ul>
    <li>A high-performance message queue for passing messages and data between different parts of the application, allowing for efficient communication and coordination between concurrent tasks.</li>
  </ul>
</details>

<details>
  <summary>Networking</summary>
  <ul>
    <li>A library for networking and communication, including support for public and local webservers, websockets, and sockets, as well as various protocols and APIs for network communication.</li>
  </ul>
</details>

<details>
  <summary>Audio Decoding</summary>
  <ul>
    <li>A library for decoding audio files and streams, including support for a wide range of audio formats and codecs.</li>
  </ul>
</details>

<details>
  <summary>Audio Playback</summary>
  <ul>
    <li>A library for playing back audio, including support for various playback modes, volume control, and audio effects.</li>
  </ul>
</details>

<details>
  <summary>MIDI Playback</summary>
  <ul>
    <li>A library for playing back MIDI files and streams, including support for various MIDI file formats and soundfonts.</li>
  </ul>
</details>


<!-- Getting Started -->
# Getting Started

<!-- Env Variables -->
## Environment Variables

It is recommended that you add the following environment variables to your .env file

`%UserProfile%/simple/operating_system/tool-windows/bin`

<!-- Prerequisites -->
## Prerequisites

### Install either Git client
<a href="https://git-scm.com/">
    <img src="https://git-scm.com/images/logo@2x.png" alt="Git" 
     width="100" 
     height="50"
         />
  </a>
  
  <br>
  <br>
 
<a href="https://www.syntevo.com/smartgit/">
    <img src="https://www.syntevo.com/assets/images/logos/smartgit-8c1aa1e2.svg" alt="Smart Git" 
     width="100" 
     height="100"
         />
  </a>
  
  ### Install Git LFS plugin
```bash
git lfs install
```

<!-- Installation -->
## Installation for Windows


### Create directory

```bash
mkdir $HOME/operating_system
```

### Clone the project

```bash
git clone https://github.com/ca2/storage-windows $HOME/operating_system/storage-windows --recurse-submodules
```

```bash
git clone https://github.com/ca2/tool-windows $HOME/operating_system/tool-windows
```

```bash
git clone https://github.com/ca2/windows-simple-solution $HOME/simple --recurse-submodules
```

## External-Build Ports (`external_build.txt`)

Submodules in `cpp-port` containing `external_build.txt` (such as `graphics3d/ktx` and `graphics3d/assimp`) hold build formulas modeled on `port/multimedia/ffmpeg` and `port/common/openssl` rather than nested upstream source submodules. By default their prebuilt outputs are downloaded and merged into `storage-<operating_system>/<architecture>/<configuration>/{include,library,binary}`; when `build_storage_<operating_system>.txt` is present in `<project_root>/../operating_system`, they download, build, and stage outputs locally. See [docs/external_build_ports.md](docs/external_build_ports.md) for the full folder and output layout.

<!-- Contact -->
## Contact

### Camilo Sasuke Thomas Borregaard Sørensen

<details>
  <summary>Website</summary>
  <ul>
    <li>https://ca2.site/</li>
  </ul>
</details>

<details>
  <summary>Email</summary>
  <ul>
    <li>camilosasuketbs@gmail.com</li>
  </ul>
</details>

<details>
  <summary>Address</summary>
  <ul>
    <li>Alameda Princesa Izabel, 3080 - Bigorrilho, Curitiba - PR, 80730-080, Brazil</li>
  </ul>
</details>

<details>
  <summary>Phone</summary>
  <ul>
    <li> +55 41 3335-7137</li>
  </ul>
</details>
