

```bash
docker build # generate image from current DockerFile
# -t for tagging image
docker build -t <image-name>:<tag> .
```


```bash
docker exec -it [container_id] bash
```
The `-it` flags let you interact with a container by allocating a pseudo-tty and keeping stdin open. Notice bash ran in the WORKDIR directory (/app) specified in the Dockerfile. From here, you have an interactive shell session inside the container to debug.



- You can examine a container's metadata in Docker by using Docker inspect:
```bash
docker inspect [container_id]
```

- Use --format to inspect specific fields from the returned JSON. For example:
```bash
docker inspect --format='{{range .NetworkSettings.Networks}}{{.IPAddress}}{{end}}' [container_id]
```



```bash
docker stop $(docker ps -q)
docker rm $(docker ps -aq)
```