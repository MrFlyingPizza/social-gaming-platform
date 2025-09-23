# Development Container

Ensures consistency of the development environment for all contributers of the Social Gaming project regardless of their host operating system.

## Prequisites
Docker Desktop on [Windows](https://docs.docker.com/desktop/setup/install/windows-install/), [MacOS](https://docs.docker.com/desktop/setup/install/mac-install/), or [Linux](https://docs.docker.com/desktop/setup/install/linux/). For automatic setup, you need the [Dev Containers](https://marketplace.visualstudio.com/items?itemName=ms-vscode-remote.remote-containers) extension.

[Visual Studio Code](https://code.visualstudio.com/), if you would like to use it to work on the project by attaching to the dev container.

Docker Desktop is a proprietary GUI application. If you are in a linux command-line environment, you can alternatively install [Docker Engine](https://docs.docker.com/engine/install/).

As a side note, Docker is not the only container runtime available as many others, like Podman or Containerd, but Docker is the most accessible one.

## Automatic Setup
Visual Studio Code should be aware of our custom Docker container environment will prompt you to open this project inside of a dev container when you open it, where VS Code will automatically create a volume and Docker container for you to work in using our own [development Dockerfile](dev.Dockerfile).

## Responding to Dev Container Changes
If there are changes to the dev container Dockerfile or configuration after syncing your local repository with remote, you should promptly recreate your dev container to reflect those changes. The dev container extension should notify you when this happens.

## Manual Setup
For whatever reason you can also manually create a Docker container, this does not require you to create a volume for the project. The directory of this README should be your working directory where you will execute commands described by the following steps.

1. Ensure Docker Desktop or Docker Engine is running, because the actual work required to run Docker containers is handled by the Docker daemon, not the CLI or GUI application.

2. Build the Docker image.
    ```sh
    docker build -f dev.Dockerfile -t social-gaming-dev .
    ```
    This command builds a new Docker image with the tag `social-gaming-dev:latest`. If there is another image with the same tag, it will become untagged.

3. Start a new Docker container using the new image and mount the working directory to the container.
    ```sh
    docker run -it --rm -v .:/social-gaming-dev -w /social-gaming-dev --name social-gaming-dev social-gaming-dev
    ```
    - The `-it` option specifies to open an interactive shell to the container. Without this option, the container will exit immediately upon startup because containers normally stay running only if its root process is running
    - The `--rm` option means that the Docker daemon will remove this container once it finishes running, it ensures you do not leave any stopped containers to clean up later.
    - The `-v` option specifies to mount the working directory on the host system to the path after `:` in the container.
    - The `-w` option sets the work directory for you to be in once your shell enters the container. Here it is set to the path where your working directory is mounted in the container.
    - The `--name` option sets the name of the container, without it, the container name will be random.

4. You can attach to this container by following the [instructions in the latter sections](#attaching-to-a-running-container).

5. Exiting the container. Simply run `exit` in the TTY to exit the container, which will stop and delete the container as well. Alternatively, you can use Docker CLI or Docker Desktop to stop the container, which will terminate any shell session still attached to the container.

### Subsequent Startup
Now that you have built the Docker image, you do not need to redo those steps. Simply run a new container with the existing Docker image.
```sh
docker run -it --rm -v social-gaming-dev:/social-gaming-dev -w /social-gaming-dev --name social-gaming-dev social-gaming-dev
```
Attach to this container by following its [respective instructions](#attaching-to-a-running-container).

### Attaching to a Running Container
If you made your own Docker container manually or detached from a running container, you can attach to the container again using the VS Code Dev Containers extension. Open the Command Palette *F1, or Ctrl + Shift + P*, and run `Dev Containers: Attach to Running Container`. 

## Updating the Docker Container Environment
There are several reasons why you might need to change the Docker container environment for everyone working on the project. Such as,
- Introducing new environment variables.
- Adding system packages using APT.
- Changing the operating system version.
- Adding system services.

If you need to do any of these, you must update the development Dockerfile and commit it to version control so that other developers can replicate your environment.

## Rebuilding the Docker Image
Should you need to rebuild the Docker image if you made your own to start a Docker container manually. It may be wise to retag the old image before building the new image so that the old image is not untagged by the new image. New images will untag old images with the same tag.

You can retag the old image through the following.
```sh
docker tag social-gaming-dev:latest social-gaming-dev:old
```
Use the command described in the [manual setup section](#manual-setup) to build the new image. 