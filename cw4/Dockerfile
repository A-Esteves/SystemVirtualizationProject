FROM node:alpine

ENV NODE_PORT=8009

# fortune-mod and fortunes
#RUN apk update && apk add fortune

# Install curl
RUN apk update && apk add curl

# fortune-mod and fortunes
RUN apk add fortune



WORKDIR /home/node/app

COPY package*.json ./

RUN npm install

COPY . .

RUN chown -R node:node /home/node

EXPOSE $NODE_PORT

USER node

CMD ["node", "tvsapp.js"]