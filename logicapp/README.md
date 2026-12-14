# Logic App — required workflow export

Professor's requirement: Event Grid → Logic App → email notification when relative humidity is below 80%.

The supplied workflow definition is committed at `logicapp/workflow-definition.json`. It uses an HTTP Request trigger with an Event Grid event-array schema and sends an Outlook email (V2) alert. The exported connection reference identifies the `outlook` managed API connection; it does not contain its authentication secret. The definition itself does not show the Event Grid subscription/filter configuration or a successful run. Verify those separately in Azure Portal Run history and Event Grid subscription settings.