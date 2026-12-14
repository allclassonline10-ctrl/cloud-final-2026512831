# Azure resource inventory — fill only from Azure Portal

Project: SenseCloud — S02 Oyster Mushroom Farm
Subscription context shown in the supplied Portal screenshot: Azure for Students
Function App shown: `Dht22Func1`
Function App location shown: Korea Central
Function App runtime shown: Node.js 22, Functions runtime ~4
Function App hosting plan shown: `ASP-nazmuliot-8f6f (Y1: 0)`
Function App OS shown: Windows
Tags shown on Function App: `course=cloud-final`, `scenario=S02`

| Resource | Name known from project | Tier / SKU | Region | Tags verified? |
|---|---|---|---|---|
| IoT Hub | `nazmul-iot87` | Not verified | Not verified | Not verified |
| Storage Account | `nazmuliot87` | Not verified | Not verified | Not verified |
| Cosmos DB | `nazmul87-cosmos-db` | Not verified | Not verified | Not verified |
| Function App | `Dht22Func1` | `ASP-nazmuliot-8f6f (Y1: 0)` | Korea Central | Yes: course, scenario |
| SignalR | Not verified | Not verified | Not verified | Not verified |
| Logic App | `hot-temp-alert` | Consumption (documented; portal verification pending) | Korea Central (documented; portal verification pending) | Not verified |
| Event Grid subscription | `hot-temp-to-logicapp` | N/A | Not verified | Not verified |
| Azure Monitor alert | `S02-Silent-Device-Alert` | Metric alert | Global (service scope) | Not verified |
| Action Group | `S02-Silent-Device-Email` | N/A | Not verified | Not verified |

Do not submit this table as complete until every “Not verified” field has been checked in Azure Portal → each resource → Overview / Properties / Tags. Resource names and tiers must not be guessed.
