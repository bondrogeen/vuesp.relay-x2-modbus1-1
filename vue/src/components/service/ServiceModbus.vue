<template>
  <div class="flex flex-col gap-4">
    <VCard variant="glass" padding="lg" class="relative has-[.z-30]:z-20">
      <div class="flex flex-wrap items-start justify-between gap-4">
        <div>
          <h2 class="text-lg font-semibold">Modbus RTU</h2>
          <p class="mt-1 text-sm text-gray-dark-25 dark:text-gray-light-10">
            {{ $t('modbus.subtitle') }}
          </p>
        </div>

        <div class="flex flex-wrap gap-2">
          <VButton type="icon" variant="outline" :title="$t('modbus.applyConnection')" :aria-label="$t('modbus.applyConnection')" @click="onApply">
            <VIcon name="check" :size="16" />
          </VButton>
          <VButton type="icon" color="blue" :title="$t('modbus.saveConnection')" :aria-label="$t('modbus.saveConnection')" @click="onSave">
            <VIcon name="save" :size="16" />
          </VButton>
        </div>
      </div>

      <p v-if="dirty" class="mt-2 text-xs text-amber-600 dark:text-amber-400">{{ $t('modbus.unsaved') }}</p>

      <div
        class="mt-4 grid grid-cols-1 gap-4 sm:grid-cols-2"
        :class="form.role === 2 ? 'lg:grid-cols-4' : 'lg:grid-cols-5'"
      >
        <VSelect
          class="sm:col-span-2 lg:col-span-1"
          :model-value="roleName"
          :items="roles"
          :label="$t('modbus.role')"
          @change="onRole"
        />
        <VSelect :model-value="baudName" :items="bauds" :disabled="form.role === 0" :label="$t('modbus.baud')" @change="onBaud" />
        <VSelect :model-value="parityName" :items="parities" :disabled="form.role === 0" :label="$t('modbus.parity')" @change="onParity" />
        <VSelect :model-value="stopBitsName" :items="stopBits" :disabled="form.role === 0" :label="$t('modbus.stopBits')" @change="onStopBits" />
        <VTextField
          v-if="form.role !== 2"
          hideMessage
          :model-value="String(form.address)"
          :disabled="form.role !== 1"
          :label="$t('modbus.address')"
          @update:model-value="onAddress"
        />
      </div>

      <p v-if="form.role === 0" class="mt-3 text-xs text-amber-600 dark:text-amber-400">{{ $t('modbus.offHint') }}</p>

      <p class="mt-3 text-xs text-gray-dark-25 dark:text-gray-light-10">
        {{ $t('modbus.format') }}: {{ formatText }} · {{ $t('modbus.pins') }}: TX 19 / RX 18 / DE 32
      </p>
    </VCard>

    <template v-if="form.role === 1">
      <div class="grid grid-cols-1 items-start gap-4 xl:grid-cols-2">
        <VCard variant="glass" padding="lg">
          <h3 class="text-base font-semibold">{{ $t('modbus.status') }}</h3>

        <div class="mt-4 grid grid-cols-2 gap-x-4 gap-y-3 sm:grid-cols-3">
          <div v-for="item in statusItems" :key="item.label">
            <div class="text-xs text-gray-dark-25 dark:text-gray-light-10">{{ item.label }}</div>
            <div class="mt-1 text-sm font-semibold" :class="item.className">{{ item.value }}</div>
          </div>
        </div>
        </VCard>

        <VCard variant="glass" padding="lg">
          <h3 class="text-base font-semibold">{{ $t('modbus.map') }}</h3>
          <p class="mt-1 text-sm text-gray-dark-25 dark:text-gray-light-10">{{ $t('modbus.mapHint') }}</p>

          <VTable class="mt-4" :headers="mapHeaders" :items="mapItems" />
        </VCard>
      </div>
    </template>

    <template v-if="form.role === 2">
      <VCard variant="glass" padding="lg">
        <div class="flex flex-wrap items-start justify-between gap-4">
          <div>
            <h3 class="text-base font-semibold">{{ $t('modbus.masterTitle') }}</h3>
            <p class="mt-1 text-sm text-gray-dark-25 dark:text-gray-light-10">{{ $t('modbus.masterHint') }}</p>
          </div>
        </div>

        <div class="mt-4 grid grid-cols-2 gap-x-4 gap-y-3 sm:grid-cols-3 lg:grid-cols-6">
          <div v-for="item in statusItems" :key="item.label">
            <div class="text-xs text-gray-dark-25 dark:text-gray-light-10">{{ item.label }}</div>
            <div class="mt-1 text-sm font-semibold" :class="item.className">{{ item.value }}</div>
          </div>
        </div>
      </VCard>

      <div class="grid grid-cols-1 items-start gap-4 xl:grid-cols-3">
      <VCard class="xl:col-span-2" variant="glass" padding="lg">
        <div class="flex flex-wrap items-start justify-between gap-4">
          <div>
            <h3 class="text-base font-semibold">{{ $t('modbus.profile') }}</h3>
            <p v-if="profileLoading" class="mt-1 text-xs text-gray-dark-25 dark:text-gray-light-10">{{ $t('modbus.profileLoading') }}</p>
            <p v-else-if="profileSending" class="mt-1 text-xs text-amber-600 dark:text-amber-400">{{ profileSendingText }}</p>
            <p v-else-if="profileDirty" class="mt-1 text-xs text-amber-600 dark:text-amber-400">{{ $t('modbus.profileDirty') }}</p>
            <p v-else-if="profileMessage" class="mt-1 text-xs text-green-600 dark:text-green-400">{{ profileMessage }}</p>
          </div>

          <div class="flex flex-wrap gap-2">
            <VButton
              type="icon"
              variant="outline"
              :disabled="profileLoading || profileSending !== null"
              :title="$t('modbus.importProfile')"
              :aria-label="$t('modbus.importProfile')"
              @click="fileInput?.click()"
            >
              <VIcon name="upload" :size="16" />
            </VButton>
            <VButton
              type="icon"
              variant="outline"
              :disabled="profileLoading || profileSending !== null"
              :title="$t('modbus.exportProfile')"
              :aria-label="$t('modbus.exportProfile')"
              @click="onExport"
            >
              <VIcon name="download" :size="16" />
            </VButton>
            <VButton
              type="icon"
              variant="outline"
              :disabled="!profileValid || profileLoading || profileSending !== null"
              :loading="profileSending === 'apply'"
              :title="$t('modbus.applyProfile')"
              :aria-label="$t('modbus.applyProfile')"
              @click="onApplyProfile"
            >
              <VIcon name="check" :size="16" />
            </VButton>
            <VButton
              type="icon"
              color="blue"
              :disabled="!profileValid || profileLoading || profileSending !== null"
              :loading="profileSending === 'save'"
              :title="$t('modbus.saveProfile')"
              :aria-label="$t('modbus.saveProfile')"
              @click="onSaveProfile"
            >
              <VIcon name="save" :size="16" />
            </VButton>
          </div>
        </div>

        <input ref="fileInput" class="hidden" type="file" accept=".bin,application/octet-stream" @change="onImport" />

        <p v-if="profileErrorText" class="mt-2 text-xs text-red-600 dark:text-red-400">{{ profileErrorText }}</p>

        <div class="mt-6 flex items-center justify-between gap-4">
          <h4 class="text-sm font-semibold">
            {{ $t('modbus.devices') }}
            <span class="ml-1 text-xs font-normal text-gray-dark-25 dark:text-gray-light-10">{{ draft.deviceCount }}/8</span>
          </h4>
          <VButton
            type="icon"
            variant="outline"
            :disabled="profileLoading || profileSending !== null || draft.deviceCount >= 8"
            :title="$t('modbus.addDevice')"
            :aria-label="$t('modbus.addDevice')"
            @click="openDevice()"
          >
            <VIcon name="add" :size="16" />
          </VButton>
        </div>

        <div class="mt-2 flex flex-col gap-2">
          <div
            v-for="(device, index) in draft.devices.slice(0, draft.deviceCount)"
            :key="`device-${index}`"
            class="flex flex-wrap items-center gap-3 rounded-lg bg-black/5 px-3 py-2 dark:bg-white/5"
          >
            <div class="min-w-0 flex-1">
              <div class="truncate text-sm font-medium">{{ device.name || device.id || `#${index + 1}` }}</div>
              <div class="truncate text-xs text-gray-dark-25 dark:text-gray-light-10">
                {{ device.id }} · {{ $t('modbus.address') }} {{ device.address }} · {{ device.interval }} ms ·
                {{ $t('modbus.timeout') }} {{ device.timeout }} ms · {{ $t('modbus.retries') }} {{ device.retries }} ·
                {{ device.enabled ? $t('modbus.enabled') : $t('modbus.disabledState') }}
              </div>
            </div>
            <VButton type="icon" variant="ghost" :title="$t('modbus.edit')" :aria-label="$t('modbus.edit')" @click="openDevice(index)">
              <VIcon name="edit" :size="16" />
            </VButton>
            <VButton type="icon" variant="ghost" color="red" :title="$t('modbus.remove')" :aria-label="$t('modbus.remove')" @click="askRemoveDevice(index)">
              <VIcon name="trash" :size="16" />
            </VButton>
          </div>
          <p v-if="!profileLoading && draft.deviceCount === 0" class="text-sm text-gray-dark-25 dark:text-gray-light-10">{{ $t('modbus.noDevices') }}</p>
        </div>


        <div class="mt-6 flex items-center justify-between gap-4">
          <h4 class="text-sm font-semibold">
            {{ $t('modbus.points') }}
            <span class="ml-1 text-xs font-normal text-gray-dark-25 dark:text-gray-light-10">{{ draft.pointCount }}/64</span>
          </h4>
          <VButton
            type="icon"
            variant="outline"
            :disabled="profileLoading || profileSending !== null || draft.pointCount >= 64 || draft.deviceCount === 0"
            :title="$t('modbus.addPoint')"
            :aria-label="$t('modbus.addPoint')"
            @click="openPoint()"
          >
            <VIcon name="add" :size="16" />
          </VButton>
        </div>

        <div class="mt-2 flex flex-col gap-2">
          <div
            v-for="(point, index) in draft.points.slice(0, draft.pointCount)"
            :key="`point-${index}`"
            class="flex flex-wrap items-center gap-3 rounded-lg bg-black/5 px-3 py-2 dark:bg-white/5"
          >
            <div class="min-w-0 flex-1">
              <div class="truncate text-sm font-medium">{{ point.name || point.id || `#${index + 1}` }}</div>
              <div class="truncate text-xs text-gray-dark-25 dark:text-gray-light-10">
                {{ deviceName(point.device) }} · FC {{ point.fc }} · {{ $t('modbus.address') }} {{ point.address }} ·
                {{ typeName(point.type) }} · {{ point.var === 0xff ? '—' : varName(point.var) }}
              </div>
            </div>

            <div class="flex items-center gap-2">
              <span class="text-sm font-medium">{{ pointValue(point) }}</span>
              <span class="rounded px-2 py-1 text-xs font-semibold" :class="qualityClass(liveOf(point)?.quality)">
                {{ qualityName(liveOf(point)?.quality) }}
              </span>
            </div>

            <template v-if="point.flags & 4">
              <VTextField
                hide-message
                class="w-28"
                :model-value="writeDrafts[index] ?? ''"
                :label="$t('modbus.writeValue')"
                @update:model-value="(v) => (writeDrafts[index] = v)"
              />
              <VButton type="icon" variant="soft" :title="$t('modbus.write')" :aria-label="$t('modbus.write')" @click="writePoint(index)">
                <VIcon name="play-circle" :size="16" />
              </VButton>
            </template>

            <VButton type="icon" variant="ghost" :title="$t('modbus.edit')" :aria-label="$t('modbus.edit')" @click="openPoint(index)">
              <VIcon name="edit" :size="16" />
            </VButton>
            <VButton type="icon" variant="ghost" color="red" :title="$t('modbus.remove')" :aria-label="$t('modbus.remove')" @click="askRemovePoint(index)">
              <VIcon name="trash" :size="16" />
            </VButton>
          </div>
          <p v-if="!profileLoading && draft.pointCount === 0" class="text-sm text-gray-dark-25 dark:text-gray-light-10">{{ $t('modbus.noPoints') }}</p>
        </div>


        <div class="mt-6 flex items-center justify-between gap-4">
          <h4 class="text-sm font-semibold">
            {{ $t('modbus.vars') }}
            <span class="ml-1 text-xs font-normal text-gray-dark-25 dark:text-gray-light-10">{{ draft.varCount }}/32</span>
          </h4>
          <VButton
            type="icon"
            variant="outline"
            :disabled="profileLoading || profileSending !== null || draft.varCount >= 32 || draft.pointCount === 0"
            :title="$t('modbus.addVar')"
            :aria-label="$t('modbus.addVar')"
            @click="openVar()"
          >
            <VIcon name="add" :size="16" />
          </VButton>
        </div>

        <div class="mt-2 flex flex-col gap-2">
          <div
            v-for="(variable, index) in draft.vars.slice(0, draft.varCount)"
            :key="`var-${index}`"
            class="flex flex-wrap items-center gap-3 rounded-lg bg-black/5 px-3 py-2 dark:bg-white/5"
          >
            <div class="min-w-0 flex-1">
              <div class="truncate text-sm font-medium">{{ variable.name || variable.id || `#${index + 1}` }}</div>
              <div class="truncate text-xs text-gray-dark-25 dark:text-gray-light-10">
                {{ variable.id }} · {{ typeName(variable.type) }} · {{ variable.point === 0xff ? '—' : pointName(variable.point) }} ·
                vars.{{ variable.id }}.value
              </div>
            </div>

            <div class="flex items-center gap-2">
              <span class="text-sm font-medium">{{ varValue(variable) }}</span>
              <span class="rounded px-2 py-1 text-xs font-semibold" :class="qualityClass(main.modbus.vars[index]?.quality)">
                {{ qualityName(main.modbus.vars[index]?.quality) }}
              </span>
            </div>

            <VButton type="icon" variant="ghost" :title="$t('modbus.edit')" :aria-label="$t('modbus.edit')" @click="openVar(index)">
              <VIcon name="edit" :size="16" />
            </VButton>
            <VButton type="icon" variant="ghost" color="red" :title="$t('modbus.remove')" :aria-label="$t('modbus.remove')" @click="askRemoveVar(index)">
              <VIcon name="trash" :size="16" />
            </VButton>
          </div>
          <p v-if="!profileLoading && draft.varCount === 0" class="text-sm text-gray-dark-25 dark:text-gray-light-10">{{ $t('modbus.noVars') }}</p>
        </div>

      </VCard>

      <VCard class="xl:col-span-1" variant="glass" padding="lg">
        <div class="flex items-start justify-between gap-2">
          <div class="min-w-0">
            <h3 class="text-base font-semibold">{{ $t('modbus.rawTitle') }}</h3>
            <p class="mt-1 text-sm text-gray-dark-25 dark:text-gray-light-10">{{ $t('modbus.rawHint') }}</p>
          </div>

          <span class="shrink-0 rounded px-2 py-1 text-xs font-semibold" :class="rawTone">{{ rawStatusText }}</span>
        </div>

        <div class="mt-4 grid grid-cols-2 gap-2">
          <VTextField
            class="col-span-2"
            hide-message
           
            :model-value="String(rawForm.slave)"
            :label="$t('modbus.rawSlave')"
            @update:model-value="(v) => (rawForm.slave = clamp(v, 1, 247))"
          />
          <div class="col-span-2">
            <VSelect
              :model-value="selectName(rawFunctions, rawForm.function)"
              :items="rawFunctions"
              :label="$t('modbus.rawFunction')"
              @change="({ value }) => (rawForm.function = value)"
            />
          </div>
          <VTextField
            hide-message
           
            :model-value="String(rawForm.address)"
            :label="$t('modbus.rawAddress')"
            @update:model-value="(v) => (rawForm.address = clamp(v, 0, 65535))"
          />
          <VTextField
            hide-message
           
            :model-value="String(rawForm.count)"
            :label="$t('modbus.rawCount')"
            @update:model-value="(v) => (rawForm.count = clamp(v, 1, 16))"
          />
        </div>

        <div class="mt-4 flex flex-wrap items-center gap-4">
          <VCheckbox :model-value="rawForm.autoCrc" @update:model-value="(v) => (rawForm.autoCrc = v)">
            {{ $t('modbus.rawAutoCrc') }}
          </VCheckbox>
          <span class="text-xs text-gray-dark-25 dark:text-gray-light-10">
            {{ rawForm.autoCrc ? $t('modbus.rawAutoHint') : $t('modbus.rawManualHint') }}
          </span>
        </div>

        <VTextField
          class="mt-4"
          hide-message
          :model-value="rawForm.request"
          :label="$t('modbus.rawRequest')"
          @update:model-value="(v) => (rawForm.request = v)"
        />

        <div class="mt-3 flex flex-wrap items-center gap-2">
          <VButton variant="outline" @click="onRawBuild">{{ $t('modbus.rawBuild') }}</VButton>
          <VButton color="blue" :disabled="!rawFormValid" :loading="rawBusy" @click="onRawSend">{{ $t('modbus.rawSend') }}</VButton>
          <span class="basis-full break-all font-mono text-xs text-gray-dark-25 dark:text-gray-light-10">{{ rawPreview }}</span>
        </div>

        <div class="mt-4 grid grid-cols-1 gap-3">
          <div>
            <div class="text-xs font-semibold text-gray-dark-25 dark:text-gray-light-10">{{ $t('modbus.rawResponse') }}</div>
            <div class="mt-1 min-h-6 break-all font-mono text-sm">{{ rawResponseHex || $t('modbus.rawEmpty') }}</div>
          </div>
          <div>
            <div class="text-xs font-semibold text-gray-dark-25 dark:text-gray-light-10">{{ $t('modbus.rawElapsed') }}</div>
            <div class="mt-1 font-mono text-sm">{{ raw.elapsed }}</div>
            <div v-if="rawExceptionCode !== null" class="mt-1 text-xs text-red-600 dark:text-red-400">
              {{ $t('modbus.exceptionCode') }}: {{ rawExceptionCode }}
            </div>
          </div>
        </div>
      </VCard>
      </div>
    </template>

    <VDialog v-if="deviceEdit !== null" size="md" :title="deviceEdit < 0 ? $t('modbus.addDevice') : $t('modbus.editDevice')" @close="deviceEdit = null">
      <form class="flex flex-col gap-4" @submit.prevent="saveDevice" @keydown.esc.stop="deviceEdit = null">
        <div class="grid grid-cols-1 gap-2 sm:grid-cols-2 lg:grid-cols-3">
          <VTextField :error="deviceErrors.id" :model-value="deviceForm.id" :label="$t('modbus.id')" @update:model-value="(v) => (deviceForm.id = v)" />
          <VTextField :error="deviceErrors.name" :model-value="deviceForm.name" :label="$t('name')" @update:model-value="(v) => (deviceForm.name = v)" />
          <VTextField
            :error="deviceErrors.address"
           
            :model-value="String(deviceForm.address)"
            :label="$t('modbus.address')"
            @update:model-value="(v) => (deviceForm.address = toInt(v))"
          />
          <VSelect
            :model-value="selectName(enabledItems, deviceForm.enabled)"
            :items="enabledItems"
            :label="$t('modbus.enabled')"
            @change="({ value }) => (deviceForm.enabled = value)"
          />
          <VTextField
            :error="deviceErrors.interval"
           
            :model-value="String(deviceForm.interval)"
            :label="$t('modbus.interval')"
            @update:model-value="(v) => (deviceForm.interval = toInt(v))"
          />
          <VTextField
            :error="deviceErrors.timeout"
           
            :model-value="String(deviceForm.timeout)"
            :label="$t('modbus.timeout')"
            @update:model-value="(v) => (deviceForm.timeout = toInt(v))"
          />
          <VTextField
            :error="deviceErrors.retries"
           
            :model-value="String(deviceForm.retries)"
            :label="$t('modbus.retries')"
            @update:model-value="(v) => (deviceForm.retries = toInt(v))"
          />
        </div>

        <div class="flex justify-end gap-2">
          <VButton type="icon" variant="outline" :title="$t('modbus.cancel')" :aria-label="$t('modbus.cancel')" @click="deviceEdit = null">
            <VIcon name="close" :size="16" />
          </VButton>
          <VButton type="icon" color="blue" :title="$t('save')" :aria-label="$t('save')" @click="saveDevice">
            <VIcon name="save" :size="16" />
          </VButton>
          <button type="submit" class="hidden" aria-hidden="true" tabindex="-1"></button>
        </div>
      </form>
    </VDialog>

    <VDialog v-if="pointEdit !== null" size="lg" :title="pointEdit < 0 ? $t('modbus.addPoint') : $t('modbus.editPoint')" @close="pointEdit = null">
      <form class="flex flex-col gap-4" @submit.prevent="savePoint" @keydown.esc.stop="pointEdit = null">
        <div class="grid grid-cols-1 gap-2 sm:grid-cols-2 lg:grid-cols-3">
          <VSelect
            :model-value="selectName(pointDeviceItems, pointForm.device)"
            :items="pointDeviceItems"
            :label="$t('modbus.device')"
            @change="({ value }) => (pointForm.device = value)"
          />
          <VTextField :error="pointErrors.id" :model-value="pointForm.id" :label="$t('modbus.id')" @update:model-value="(v) => (pointForm.id = v)" />
          <VTextField :error="pointErrors.name" :model-value="pointForm.name" :label="$t('name')" @update:model-value="(v) => (pointForm.name = v)" />
          <VSelect
            :model-value="selectName(fcItems, pointForm.fc)"
            :items="fcItems"
            :label="$t('modbus.fc')"
            @change="({ value }) => (pointForm.fc = value)"
          />
          <VTextField
            :error="pointErrors.address"
           
            :model-value="String(pointForm.address)"
            :label="$t('modbus.address')"
            @update:model-value="(v) => (pointForm.address = toInt(v))"
          />
          <VSelect
            :model-value="selectName(typeItems, pointForm.type)"
            :items="typeItems"
            :label="$t('modbus.type')"
            @change="({ value }) => onPointType(value)"
          />
          <VSelect
            :model-value="selectName(pointVarItems, pointForm.var)"
            :items="pointVarItems"
            :label="$t('modbus.variable')"
            @change="({ value }) => (pointForm.var = value)"
          />
          <VTextField
            :error="pointErrors.registers"
           
            :model-value="String(pointForm.registers)"
            :label="$t('modbus.registers')"
            @update:model-value="(v) => (pointForm.registers = toInt(v))"
          />
          <VTextField
            :error="pointErrors.decimals"
           
            :model-value="String(pointForm.decimals)"
            :label="$t('modbus.decimals')"
            @update:model-value="(v) => (pointForm.decimals = toInt(v))"
          />
          <VTextField hide-message :model-value="String(pointForm.scale)" :label="$t('modbus.scale')" @update:model-value="(v) => (pointForm.scale = toNumber(v, 1))" />
          <VTextField hide-message :model-value="String(pointForm.offset)" :label="$t('modbus.offset')" @update:model-value="(v) => (pointForm.offset = toNumber(v, 0))" />
          <VTextField :error="pointErrors.unit" :model-value="pointForm.unit" :label="$t('modbus.unit')" @update:model-value="(v) => (pointForm.unit = v)" />
        </div>

        <div class="flex flex-wrap gap-4">
          <VCheckbox
            v-if="pointForm.fc === 1 || pointForm.fc === 3"
            :model-value="Boolean(pointForm.flags & 4)"
            @update:model-value="(v) => setFlag(pointForm, 4, v)"
          >
            {{ $t('modbus.writable') }}
          </VCheckbox>
          <VCheckbox :model-value="Boolean(pointForm.flags & 2)" @update:model-value="(v) => setFlag(pointForm, 2, v)">
            {{ $t('modbus.byteLittle') }}
          </VCheckbox>
          <VCheckbox :model-value="Boolean(pointForm.flags & 1)" @update:model-value="(v) => setFlag(pointForm, 1, v)">
            {{ $t('modbus.wordLittle') }}
          </VCheckbox>
        </div>

        <p v-if="pointErrors.device || pointErrors.var" class="text-xs text-red-600 dark:text-red-400">
          {{ pointErrors.device || pointErrors.var }}
        </p>

        <div class="flex justify-end gap-2">
          <VButton type="icon" variant="outline" :title="$t('modbus.cancel')" :aria-label="$t('modbus.cancel')" @click="pointEdit = null">
            <VIcon name="close" :size="16" />
          </VButton>
          <VButton type="icon" color="blue" :title="$t('save')" :aria-label="$t('save')" @click="savePoint">
            <VIcon name="save" :size="16" />
          </VButton>
          <button type="submit" class="hidden" aria-hidden="true" tabindex="-1"></button>
        </div>
      </form>
    </VDialog>

    <VDialog v-if="varEdit !== null" size="md" :title="varEdit < 0 ? $t('modbus.addVar') : $t('modbus.editVar')" @close="varEdit = null">
      <form class="flex flex-col gap-4" @submit.prevent="saveVar" @keydown.esc.stop="varEdit = null">
        <div class="grid grid-cols-1 gap-2 sm:grid-cols-2">
          <VTextField :error="varErrors.id" :model-value="varForm.id" :label="$t('modbus.id')" @update:model-value="(v) => (varForm.id = v)" />
          <VTextField :error="varErrors.name" :model-value="varForm.name" :label="$t('name')" @update:model-value="(v) => (varForm.name = v)" />
          <VSelect
            :model-value="selectName(typeItems, varForm.type)"
            :items="typeItems"
            :label="$t('modbus.type')"
            @change="({ value }) => onVarType(value)"
          />
          <VSelect
            :model-value="selectName(varPointItems, varForm.point)"
            :items="varPointItems"
            :label="$t('modbus.point')"
            @change="({ value }) => (varForm.point = value)"
          />
          <VTextField :error="varErrors.unit" :model-value="varForm.unit" :label="$t('modbus.unit')" @update:model-value="(v) => (varForm.unit = v)" />
          <VTextField
            :error="varErrors.decimals"
           
            :model-value="String(varForm.decimals)"
            :label="$t('modbus.decimals')"
            @update:model-value="(v) => (varForm.decimals = toInt(v))"
          />
        </div>

        <p v-if="varErrors.point" class="text-xs text-red-600 dark:text-red-400">
          {{ varErrors.point }}
        </p>

        <div class="flex justify-end gap-2">
          <VButton type="icon" variant="outline" :title="$t('modbus.cancel')" :aria-label="$t('modbus.cancel')" @click="varEdit = null">
            <VIcon name="close" :size="16" />
          </VButton>
          <VButton type="icon" color="blue" :title="$t('save')" :aria-label="$t('save')" @click="saveVar">
            <VIcon name="save" :size="16" />
          </VButton>
          <button type="submit" class="hidden" aria-hidden="true" tabindex="-1"></button>
        </div>
      </form>
    </VDialog>

    <VDialog v-if="deleteTarget" size="sm" :title="$t('modbus.deleteTitle')" @close="deleteTarget = null">
      <p class="text-sm text-gray-dark-30 dark:text-gray-main">{{ deleteHint }}</p>
      <div class="mt-4 flex justify-end gap-2">
        <VButton type="icon" variant="outline" :title="$t('modbus.cancel')" :aria-label="$t('modbus.cancel')" @click="deleteTarget = null">
          <VIcon name="close" :size="16" />
        </VButton>
        <VButton type="icon" color="red" :title="$t('modbus.remove')" :aria-label="$t('modbus.remove')" @click="confirmDelete">
          <VIcon name="trash" :size="16" />
        </VButton>
      </div>
    </VDialog>
  </div>
</template>

<script setup lang="ts">
import type { IListItem, IModbus, IModbusDevice, IModbusPoint, IModbusProfile, IModbusRaw, IModbusVar, TMessage } from '@/types';
import type { TCommand } from '@/generated/protocol';

import { computed, onUnmounted, reactive, ref, watch } from 'vue';

import { KEY } from '@/utils/const';
import { CMD } from '@/generated/protocol';
import { struct } from '@/assets/js/';

import { useConnection } from '@/composables/useConnection';
import { useLocale } from '@/composables/useLocale';

import { VButton, VCard, VCheckbox, VDialog, VIcon, VSelect, VTable, VTextField } from 'vuesp-components/components';

interface IDeviceForm {
  id: string;
  name: string;
  address: number;
  enabled: number;
  interval: number;
  timeout: number;
  retries: number;
}

interface IPointForm {
  device: number;
  id: string;
  name: string;
  fc: number;
  address: number;
  type: number;
  flags: number;
  registers: number;
  decimals: number;
  scale: number;
  offset: number;
  unit: string;
  var: number;
}

interface IVarForm {
  id: string;
  name: string;
  type: number;
  flags: number;
  unit: string;
  decimals: number;
  point: number;
}

type TProfileAction = 'apply' | 'save';
type TDeleteKind = 'device' | 'point' | 'var';

interface IDeleteTarget {
  kind: TDeleteKind;
  index: number;
  name: string;
}

const { $t } = useLocale();

const TYPE_U16 = 0;
const TYPE_S16 = 1;
const TYPE_U32 = 2;
const TYPE_S32 = 3;
const TYPE_U64 = 4;
const TYPE_S64 = 5;
const TYPE_FLOAT32 = 6;
const TYPE_FLOAT64 = 7;
const TYPE_BOOL = 8;
const TYPE_STRING = 9;
const TYPE_BIT = 10;
const TYPE_ENUM = 11;
const TYPE_BCD = 12;

const NONE = 255;

const roles: IListItem<number>[] = [
  { name: $t('modbus.off'), value: 0 },
  { name: $t('modbus.slave'), value: 1 },
  { name: $t('modbus.master'), value: 2 },
];

const bauds: IListItem<number>[] = [
  { name: '4800', value: 4800 },
  { name: '9600', value: 9600 },
  { name: '19200', value: 19200 },
];

const parities: IListItem<number>[] = [
  { name: $t('modbus.parityNone'), value: 0 },
  { name: $t('modbus.parityEven'), value: 1 },
  { name: $t('modbus.parityOdd'), value: 2 },
];

const stopBits: IListItem<number>[] = [
  { name: '1', value: 1 },
  { name: '2', value: 2 },
];

const enabledItems: IListItem<number>[] = [
  { name: $t('modbus.enabled'), value: 1 },
  { name: $t('modbus.disabledState'), value: 0 },
];

const fcItems: IListItem<number>[] = [
  { name: '01 · Coils', value: 1 },
  { name: '02 · Discrete', value: 2 },
  { name: '03 · Holding', value: 3 },
  { name: '04 · Input', value: 4 },
];

const typeItems: IListItem<number>[] = [
  { name: 'U16', value: TYPE_U16 },
  { name: 'S16', value: TYPE_S16 },
  { name: 'U32', value: TYPE_U32 },
  { name: 'S32', value: TYPE_S32 },
  { name: 'U64', value: TYPE_U64 },
  { name: 'S64', value: TYPE_S64 },
  { name: 'Float32', value: TYPE_FLOAT32 },
  { name: 'Float64', value: TYPE_FLOAT64 },
  { name: 'Bool', value: TYPE_BOOL },
  { name: 'String', value: TYPE_STRING },
  { name: 'Bit', value: TYPE_BIT },
  { name: 'Enum', value: TYPE_ENUM },
  { name: 'BCD', value: TYPE_BCD },
];

const rawFunctions: IListItem<number>[] = [
  { name: '01 · Coils', value: 1 },
  { name: '02 · Discrete', value: 2 },
  { name: '03 · Holding', value: 3 },
  { name: '04 · Input', value: 4 },
];

const mapHeaders = [
  { name: $t('modbus.type'), key: 'type', className: '' },
  { name: $t('modbus.address'), key: 'address', className: '' },
  { name: $t('modbus.target'), key: 'target', className: '' },
];

const mapItems = computed(() => [
  { type: $t('modbus.coil'), address: '0–1', target: $t('modbus.relays') },
  { type: $t('modbus.coil'), address: '2–7', target: $t('modbus.padsOutput') },
  { type: $t('modbus.discrete'), address: '0–1', target: $t('modbus.inputs') },
  { type: $t('modbus.discrete'), address: '2–7', target: $t('modbus.pads') },
  { type: $t('modbus.holding'), address: '0–2', target: $t('modbus.masks') },
  { type: $t('modbus.holding'), address: '3–5', target: $t('modbus.version') },
  { type: $t('modbus.holding'), address: '6–7', target: $t('modbus.uptime') },
  { type: $t('modbus.holding'), address: '8–13', target: $t('modbus.settings') },
]);

let timer: ReturnType<typeof setInterval> | null = null;

const form = reactive({ role: 0, address: 1, baud: 9600, parity: 0, stopBits: 1 });
const dirty = ref(false);
let profileLoaded = false;
let modbusLoaded = false;

const fileInput = ref<HTMLInputElement | null>(null);
const profileDirty = ref(false);
const profileLoading = ref(true);
const profileSending = ref<TProfileAction | null>(null);
const profileMessage = ref('');
const profileError = ref('');
const draft = ref<IModbusProfile>(emptyProfile());
const writeDrafts = reactive<Record<number, string>>({});

let profileAckTimer: ReturnType<typeof setTimeout> | null = null;
let profileSentSnapshot = '';

const deviceEdit = ref<number | null>(null);
const deviceForm = reactive<IDeviceForm>(emptyDevice(0));
const deviceErrors = reactive<Record<string, string>>({});
const pointEdit = ref<number | null>(null);
const pointForm = reactive<IPointForm>(emptyPoint(0));
const pointErrors = reactive<Record<string, string>>({});
const varEdit = ref<number | null>(null);
const varForm = reactive<IVarForm>(emptyVar(0));
const varErrors = reactive<Record<string, string>>({});

const deleteTarget = ref<IDeleteTarget | null>(null);

const rawForm = reactive({ slave: 1, function: 3, address: 0, count: 1, autoCrc: true, request: '' });

function emptyDevice(index: number): IDeviceForm {
  return { id: `dev${index + 1}`, name: '', address: index + 1, enabled: 1, interval: 1000, timeout: 500, retries: 1 };
}

function emptyPoint(index: number): IPointForm {
  return {
    device: 0,
    id: `p${index + 1}`,
    name: '',
    fc: 3,
    address: 0,
    type: TYPE_U16,
    flags: 0,
    registers: 1,
    decimals: 0,
    scale: 1,
    offset: 0,
    unit: '',
    var: NONE,
  };
}

function emptyVar(index: number): IVarForm {
  return { id: `v${index + 1}`, name: '', type: TYPE_U16, flags: 0, unit: '', decimals: 0, point: index < 64 ? index : NONE };
}

function makeDevice(): IModbusDevice {
  return { id: '', name: '', address: 1, enabled: 1, interval: 1000, timeout: 500, retries: 1 };
}

function makePoint(): IModbusPoint {
  return {
    device: 0,
    id: '',
    name: '',
    fc: 3,
    address: 0,
    type: TYPE_U16,
    flags: 0,
    registers: 1,
    decimals: 0,
    scale: 1,
    offset: 0,
    unit: '',
    var: NONE,
  };
}

function makeVar(): IModbusVar {
  return { id: '', name: '', type: TYPE_U16, flags: 0, unit: '', decimals: 0, point: NONE };
}

function emptyProfile(): IModbusProfile {
  return {
    command: 0,
    version: 1,
    deviceCount: 0,
    pointCount: 0,
    varCount: 0,
    reserved: 0,
    devices: Array.from({ length: 8 }, makeDevice),
    points: Array.from({ length: 64 }, makePoint),
    vars: Array.from({ length: 32 }, makeVar),
  };
}

function normalizeProfile(value: IModbusProfile): IModbusProfile {
  const pick = <T extends object>(source: T | undefined, fallback: T): T => ({ ...fallback, ...(source ?? {}) });
  const devices = Array.from({ length: 8 }, (_, i) => pick(value.devices?.[i], makeDevice()));
  const points = Array.from({ length: 64 }, (_, i) => pick(value.points?.[i], makePoint()));
  const vars = Array.from({ length: 32 }, (_, i) => pick(value.vars?.[i], makeVar()));

  return {
    command: 0,
    version: value.version || 1,
    deviceCount: Math.min(8, value.deviceCount || 0),
    pointCount: Math.min(64, value.pointCount || 0),
    varCount: Math.min(32, value.varCount || 0),
    reserved: 0,
    devices,
    points,
    vars,
  };
}

const stopTimer = () => {
  if (timer) clearInterval(timer);
  timer = null;
};

const clearProfileAck = () => {
  if (profileAckTimer) clearTimeout(profileAckTimer);
  profileAckTimer = null;
};

const completeProfileSend = (incoming: IModbusProfile) => {
  clearProfileAck();
  const action = profileSending.value;
  profileSending.value = null;

  if (!action) return;

  // The firmware silently keeps the old profile when validation fails. Compare
  // the reply with the snapshot we sent so the UI does not report a false save.
  if (JSON.stringify(incoming) === profileSentSnapshot) {
    draft.value = incoming;
    profileDirty.value = false;
    profileMessage.value = action === 'apply' ? $t('modbus.profileApplied') : $t('modbus.profileSaved');
    profileError.value = '';
  } else {
    profileError.value = $t('modbus.profileRejected');
  }
};

const onMessage = ({ key, object }: TMessage) => {
  if (key === KEY.MODBUSPROFILE) {
    profileLoaded = true;
    profileLoading.value = false;
    if (modbusLoaded) stopTimer();
    if (!object) return;

    const incoming = normalizeProfile(object as unknown as IModbusProfile);
    if (profileSending.value) {
      completeProfileSend(incoming);
      return;
    }

    if (!profileDirty.value) draft.value = incoming;
    return;
  }
  if (key !== KEY.MODBUS) return;

  modbusLoaded = true;
  if (profileLoaded) stopTimer();

  if (!dirty.value) return;
  if (!object) return;
  const value = object as IModbus;
  if (
    value.role === form.role &&
    value.address === form.address &&
    value.baud === form.baud &&
    value.parity === form.parity &&
    value.stopBits === form.stopBits
  ) {
    dirty.value = false;
  }
};

const { main, onSend } = useConnection((send) => {
  send(KEY.MODBUS, { command: CMD.GET });
  send(KEY.MODBUSPROFILE, { command: CMD.GET });
  send(KEY.MODBUSRAW, { command: CMD.GET });

  if (timer) return;
  let attempts = 0;
  timer = setInterval(() => {
    attempts += 1;
    if (attempts > 5) {
      profileLoading.value = false;
      if (!profileLoaded) profileError.value = $t('modbus.profileNoResponse');
      return stopTimer();
    }
    send(KEY.MODBUS, { command: CMD.GET });
    send(KEY.MODBUSPROFILE, { command: CMD.GET });
    send(KEY.MODBUSRAW, { command: CMD.GET });
  }, 2000);
}, onMessage);

onUnmounted(() => {
  stopTimer();
  clearProfileAck();
});

const status = computed(() => main.value.modbus as IModbus);

// Пока пользователь редактирует, live-кадры не должны затирать draft.
watch(
  status,
  (value) => {
    if (dirty.value) return;
    form.role = value.role;
    form.address = value.address;
    form.baud = value.baud;
    form.parity = value.parity;
    form.stopBits = value.stopBits;
  },
  { immediate: true },
);
const raw = computed(() => (main.value.modbusRaw ?? {}) as IModbusRaw);

const roleName = computed(() => roles.find((role) => role.value === form.role)?.name ?? $t('modbus.off'));
const baudName = computed(() => String(form.baud));
const parityName = computed(() => parities.find((item) => item.value === form.parity)?.name ?? $t('modbus.parityNone'));
const stopBitsName = computed(() => String(form.stopBits));

const formatText = computed(() => {
  const parity = form.parity === 1 ? 'E' : form.parity === 2 ? 'O' : 'N';
  return `8${parity}${form.stopBits}`;
});

const statusText = computed(() => {
  if (status.value.role === 0) return $t('modbus.off');
  if (status.value.role === 2) return status.value.status === 1 ? $t('modbus.polling') : $t('modbus.error');
  if (status.value.status === 1) return $t('modbus.listening');
  return $t('modbus.error');
});

const lastErrorText = computed(() => {
  const errors: Record<number, string> = {
    0: $t('modbus.noError'),
    1: $t('modbus.crc'),
    2: $t('modbus.addressError'),
    3: $t('modbus.functionError'),
    4: $t('modbus.rangeError'),
    5: $t('modbus.frameError'),
  };
  return errors[status.value.lastError] ?? $t('modbus.noError');
});

const statusItems = computed(() => {
  const online = status.value.status === 1;
  return [
    { label: $t('modbus.state'), value: statusText.value, className: online ? 'text-green-600 dark:text-green-400' : 'text-red-600 dark:text-red-400' },
    {
      label: $t('modbus.lastError'),
      value: status.value.lastError ? `${lastErrorText.value} (${status.value.lastError})` : lastErrorText.value,
      className: status.value.lastError ? 'text-red-600 dark:text-red-400' : '',
    },
    { label: $t('modbus.requests'), value: String(status.value.requests), className: '' },
    { label: $t('modbus.errors'), value: String(status.value.errors), className: status.value.errors ? 'text-amber-600 dark:text-amber-400' : '' },
    { label: $t('modbus.lastFunction'), value: status.value.lastFunction ? `0x${status.value.lastFunction.toString(16).toUpperCase()}` : '—', className: '' },
    { label: $t('modbus.lastAddress'), value: status.value.lastAddress ? String(status.value.lastAddress) : '—', className: '' },
  ];
});

const clamp = (value: string | number, min: number, max: number) => {
  const parsed = typeof value === 'number' ? value : Number(String(value).replace(',', '.'));
  if (!Number.isFinite(parsed)) return min;
  return Math.min(max, Math.max(min, Math.trunc(parsed)));
};

// Editors accept out-of-range numbers and explain them inline instead of
// silently clamping the value under the cursor.
const toInt = (value: string | number, fallback = 0) => {
  const parsed = typeof value === 'number' ? value : Number(String(value).replace(',', '.'));
  return Number.isFinite(parsed) ? Math.trunc(parsed) : fallback;
};

const clearErrors = (errors: Record<string, string>) => {
  for (const key of Object.keys(errors)) delete errors[key];
};

const duplicateId = (list: Array<{ id: string }>, count: number, skip: number, id: string) => {
  const value = id.trim();
  if (!value) return false;
  for (let i = 0; i < count; i++) {
    if (i !== skip && list[i]?.id === value) return true;
  }
  return false;
};

const toNumber = (value: string, fallback: number) => {
  const parsed = Number(String(value).replace(',', '.'));
  return Number.isFinite(parsed) ? parsed : fallback;
};

const selectName = (items: IListItem<number>[], value: number) => items.find((item) => item.value === value)?.name ?? '';

const typeName = (value: number) => typeItems.find((item) => item.value === value)?.name ?? String(value);
const deviceName = (index: number) => {
  if (index === NONE || index < 0) return '—';
  const device = draft.value.devices[index];
  return device?.name || device?.id || `#${index + 1}`;
};
const pointName = (index: number) => {
  if (index === NONE || index < 0) return '—';
  const point = draft.value.points[index];
  return point?.name || point?.id || `#${index + 1}`;
};
const varName = (index: number) => {
  if (index === NONE || index < 0) return '—';
  const variable = draft.value.vars[index];
  return variable?.name || variable?.id || `#${index + 1}`;
};

const pointDeviceItems = computed<IListItem<number>[]>(() =>
  draft.value.devices.slice(0, draft.value.deviceCount).map((device, index) => ({
    name: device.name || device.id || `#${index + 1}`,
    value: index,
  })),
);

const pointVarItems = computed<IListItem<number>[]>(() => [
  { name: '—', value: NONE },
  ...draft.value.vars.slice(0, draft.value.varCount).map((variable, index) => ({
    name: variable.name || variable.id || `#${index + 1}`,
    value: index,
  })),
]);

const varPointItems = computed<IListItem<number>[]>(() => [
  { name: '—', value: NONE },
  ...draft.value.points.slice(0, draft.value.pointCount).map((point, index) => ({
    name: point.name || point.id || `#${index + 1}`,
    value: index,
  })),
]);

const profileErrors = computed<string[]>(() => {
  const errors: string[] = [];
  const ids = new Set<string>();

  if (draft.value.deviceCount > 8) errors.push($t('modbus.limitDevices'));

  for (let i = 0; i < draft.value.deviceCount; i++) {
    const device = draft.value.devices[i];
    if (!device?.id) errors.push(`${$t('modbus.device')} #${i + 1}: ${$t('modbus.id')}`);
    else if (ids.has(device.id)) errors.push(`${$t('modbus.duplicateId')}: ${device.id}`);
    else ids.add(device.id);

    if (device && (device.address < 1 || device.address > 247)) errors.push(`${$t('modbus.device')} #${i + 1}: ${$t('modbus.address')}`);
    if (device && device.interval < 100) errors.push(`${$t('modbus.device')} #${i + 1}: ${$t('modbus.interval')}`);
    if (device && device.timeout < 50) errors.push(`${$t('modbus.device')} #${i + 1}: ${$t('modbus.timeout')}`);
    if (device && device.retries > 5) errors.push(`${$t('modbus.device')} #${i + 1}: ${$t('modbus.retries')}`);
  }

  if (draft.value.pointCount > 64) errors.push($t('modbus.limitPoints'));

  ids.clear();
  for (let i = 0; i < draft.value.pointCount; i++) {
    const point = draft.value.points[i];
    if (!point?.id) errors.push(`${$t('modbus.point')} #${i + 1}: ${$t('modbus.id')}`);
    else if (ids.has(point.id)) errors.push(`${$t('modbus.duplicateId')}: ${point.id}`);
    else ids.add(point.id);

    if (point && point.device >= draft.value.deviceCount) errors.push(`${$t('modbus.point')} #${i + 1}: ${$t('modbus.device')}`);
    if (point && (point.fc < 1 || point.fc > 4)) errors.push(`${$t('modbus.point')} #${i + 1}: ${$t('modbus.fc')}`);
    if (point && (point.address < 0 || point.address > 65535)) errors.push(`${$t('modbus.point')} #${i + 1}: ${$t('modbus.address')}`);
    if (point && point.var !== NONE && point.var >= draft.value.varCount) errors.push(`${$t('modbus.point')} #${i + 1}: ${$t('modbus.variable')}`);
  }

  if (draft.value.varCount > 32) errors.push($t('modbus.limitVars'));

  ids.clear();
  for (let i = 0; i < draft.value.varCount; i++) {
    const variable = draft.value.vars[i];
    if (!variable?.id) errors.push(`${$t('modbus.vars')} #${i + 1}: ${$t('modbus.id')}`);
    else if (ids.has(variable.id)) errors.push(`${$t('modbus.duplicateId')}: ${variable.id}`);
    else ids.add(variable.id);

    if (variable && variable.point !== NONE && variable.point >= draft.value.pointCount) {
      errors.push(`${$t('modbus.vars')} #${i + 1}: ${$t('modbus.point')}`);
    }
  }

  return errors;
});

const profileValid = computed(() => profileErrors.value.length === 0);
const profileErrorText = computed(() => profileError.value || profileErrors.value[0] || '');
const profileSendingText = computed(() => (profileSending.value === 'save' ? $t('modbus.profileSaving') : $t('modbus.profileApplying')));
const deleteHint = computed(() => (deleteTarget.value ? $t('modbus.deleteHint', { name: deleteTarget.value.name }) : ''));

const liveOf = (point: IModbusPoint) => {
  if (!point || point.var === NONE) return undefined;
  return main.value.modbus.vars[point.var];
};

const pointValue = (point: IModbusPoint) => {
  const live = liveOf(point);
  if (!live) return '—';
  if (live.quality !== 0) return '—';
  if (point.type === TYPE_STRING) return live.text || '—';

  const value = Number(live.value).toFixed(point.decimals || 0);
  return point.unit ? `${value} ${point.unit}` : value;
};

const varValue = (variable: IModbusVar) => {
  if (variable.point === NONE) return '—';
  const point = draft.value.points[variable.point];
  if (!point) return '—';
  const live = liveOf(point);
  if (!live || live.quality !== 0) return '—';
  if (point.type === TYPE_STRING) return live.text || '—';
  const value = Number(live.value).toFixed(variable.decimals || 0);
  return variable.unit ? `${value} ${variable.unit}` : value;
};

const qualityName = (quality?: number) => {
  if (quality === 0) return $t('modbus.qOk');
  if (quality === 1 || quality === undefined) return $t('modbus.qStale');
  if (quality === 3) return $t('modbus.qDisabled');
  return $t('modbus.qError');
};

const qualityClass = (quality?: number) => {
  if (quality === 0) return 'bg-green-500/15 text-green-700 dark:text-green-300';
  if (quality === 1 || quality === undefined) return 'bg-gray-500/15 text-gray-700 dark:text-gray-300';
  if (quality === 3) return 'bg-gray-500/15 text-gray-700 dark:text-gray-300';
  return 'bg-red-500/15 text-red-700 dark:text-red-300';
};

const markDirty = () => {
  profileDirty.value = true;
  profileMessage.value = '';
  profileError.value = '';
};

const setFlag = (target: { flags: number }, flag: number, value: boolean) => {
  target.flags = value ? target.flags | flag : target.flags & ~flag;
};

const onPointType = (value: number) => {
  pointForm.type = value;
  // Float values are unreadable with zero decimals; give them a sane default.
  if ((value === TYPE_FLOAT32 || value === TYPE_FLOAT64) && pointForm.decimals === 0) pointForm.decimals = 2;
};

const onVarType = (value: number) => {
  varForm.type = value;
  if ((value === TYPE_FLOAT32 || value === TYPE_FLOAT64) && varForm.decimals === 0) varForm.decimals = 2;
};

const rangeError = () => $t('modbus.outOfRange');
const tooLong = (max: number) => $t('modbus.maxLength', { max });

const validateDeviceForm = () => {
  clearErrors(deviceErrors);
  let ok = true;
  const id = deviceForm.id.trim();

  if (!id) {
    deviceErrors.id = $t('modbus.required');
    ok = false;
  } else if (id.length > 11) {
    deviceErrors.id = tooLong(11);
    ok = false;
  } else if (duplicateId(draft.value.devices, draft.value.deviceCount, deviceEdit.value ?? -1, id)) {
    deviceErrors.id = $t('modbus.duplicateId');
    ok = false;
  }

  if (deviceForm.name.length > 19) {
    deviceErrors.name = tooLong(19);
    ok = false;
  }

  if (deviceForm.address < 1 || deviceForm.address > 247) {
    deviceErrors.address = rangeError();
    ok = false;
  }
  if (deviceForm.interval < 100 || deviceForm.interval > 600000) {
    deviceErrors.interval = rangeError();
    ok = false;
  }
  if (deviceForm.timeout < 50 || deviceForm.timeout > 10000) {
    deviceErrors.timeout = rangeError();
    ok = false;
  }
  if (deviceForm.retries < 0 || deviceForm.retries > 5) {
    deviceErrors.retries = rangeError();
    ok = false;
  }

  return ok;
};

const validatePointForm = () => {
  clearErrors(pointErrors);
  let ok = true;
  const id = pointForm.id.trim();

  if (!id) {
    pointErrors.id = $t('modbus.required');
    ok = false;
  } else if (id.length > 11) {
    pointErrors.id = tooLong(11);
    ok = false;
  } else if (duplicateId(draft.value.points, draft.value.pointCount, pointEdit.value ?? -1, id)) {
    pointErrors.id = $t('modbus.duplicateId');
    ok = false;
  }

  if (pointForm.name.length > 19) {
    pointErrors.name = tooLong(19);
    ok = false;
  }
  if (pointForm.unit.length > 7) {
    pointErrors.unit = tooLong(7);
    ok = false;
  }

  if (pointForm.device < 0 || pointForm.device >= draft.value.deviceCount) {
    pointErrors.device = rangeError();
    ok = false;
  }
  if (pointForm.address < 0 || pointForm.address > 65535) {
    pointErrors.address = rangeError();
    ok = false;
  }
  if (pointForm.registers < 1 || pointForm.registers > 16) {
    pointErrors.registers = rangeError();
    ok = false;
  }
  if (pointForm.decimals < 0 || pointForm.decimals > 6) {
    pointErrors.decimals = rangeError();
    ok = false;
  }
  if (pointForm.var !== NONE && (pointForm.var < 0 || pointForm.var >= draft.value.varCount)) {
    pointErrors.var = rangeError();
    ok = false;
  }

  return ok;
};

const validateVarForm = () => {
  clearErrors(varErrors);
  let ok = true;
  const id = varForm.id.trim();

  if (!id) {
    varErrors.id = $t('modbus.required');
    ok = false;
  } else if (id.length > 15) {
    varErrors.id = tooLong(15);
    ok = false;
  } else if (duplicateId(draft.value.vars, draft.value.varCount, varEdit.value ?? -1, id)) {
    varErrors.id = $t('modbus.duplicateId');
    ok = false;
  }

  if (varForm.name.length > 19) {
    varErrors.name = tooLong(19);
    ok = false;
  }
  if (varForm.unit.length > 7) {
    varErrors.unit = tooLong(7);
    ok = false;
  }

  if (varForm.point !== NONE && (varForm.point < 0 || varForm.point >= draft.value.pointCount)) {
    varErrors.point = rangeError();
    ok = false;
  }
  if (varForm.decimals < 0 || varForm.decimals > 6) {
    varErrors.decimals = rangeError();
    ok = false;
  }

  return ok;
};

const openDevice = (index?: number) => {
  clearErrors(deviceErrors);
  if (index === undefined) {
    if (draft.value.deviceCount >= 8) return;
    Object.assign(deviceForm, emptyDevice(draft.value.deviceCount));
    deviceEdit.value = -1;
  } else {
    Object.assign(deviceForm, draft.value.devices[index]);
    deviceEdit.value = index;
  }
};

const saveDevice = () => {
  if (deviceEdit.value === null) return;
  if (!validateDeviceForm()) return;

  if (deviceEdit.value < 0) {
    if (draft.value.deviceCount >= 8) return;
    draft.value.devices[draft.value.deviceCount] = { ...deviceForm };
    draft.value.deviceCount += 1;
  } else {
    draft.value.devices[deviceEdit.value] = { ...deviceForm };
  }

  deviceEdit.value = null;
  markDirty();
};

const askRemoveDevice = (index: number) => {
  for (let i = 0; i < draft.value.pointCount; i++) {
    if (draft.value.points[i].device === index) {
      profileError.value = $t('modbus.deviceInUse');
      return;
    }
  }

  deleteTarget.value = { kind: 'device', index, name: deviceName(index) };
};

const performRemoveDevice = (index: number) => {
  draft.value.devices.splice(index, 1);
  draft.value.devices.push(makeDevice());
  draft.value.deviceCount -= 1;

  for (let i = 0; i < draft.value.pointCount; i++) {
    if (draft.value.points[i].device > index) draft.value.points[i].device -= 1;
  }

  deviceEdit.value = null;
  markDirty();
};

const openPoint = (index?: number) => {
  clearErrors(pointErrors);
  if (index === undefined) {
    if (draft.value.pointCount >= 64) return;
    Object.assign(pointForm, emptyPoint(draft.value.pointCount));
    pointForm.device = Math.min(pointForm.device, Math.max(0, draft.value.deviceCount - 1));
    pointEdit.value = -1;
  } else {
    Object.assign(pointForm, draft.value.points[index]);
    pointEdit.value = index;
  }
};

const savePoint = () => {
  if (pointEdit.value === null) return;
  if (!validatePointForm()) return;

  if (pointEdit.value < 0) {
    if (draft.value.pointCount >= 64) return;
    draft.value.points[draft.value.pointCount] = { ...pointForm };
    draft.value.pointCount += 1;
  } else {
    draft.value.points[pointEdit.value] = { ...pointForm };
  }

  pointEdit.value = null;
  markDirty();
};

const askRemovePoint = (index: number) => {
  deleteTarget.value = { kind: 'point', index, name: pointName(index) };
};

const performRemovePoint = (index: number) => {
  draft.value.points.splice(index, 1);
  draft.value.points.push(makePoint());
  draft.value.pointCount -= 1;

  for (let i = 0; i < draft.value.varCount; i++) {
    if (draft.value.vars[i].point === index) draft.value.vars[i].point = NONE;
    else if (draft.value.vars[i].point > index) draft.value.vars[i].point -= 1;
  }

  pointEdit.value = null;
  markDirty();
};

const openVar = (index?: number) => {
  clearErrors(varErrors);
  if (index === undefined) {
    if (draft.value.varCount >= 32) return;
    Object.assign(varForm, emptyVar(draft.value.varCount));
    varForm.point = Math.min(varForm.point, Math.max(0, draft.value.pointCount - 1));
    varEdit.value = -1;
  } else {
    Object.assign(varForm, draft.value.vars[index]);
    varEdit.value = index;
  }
};

const saveVar = () => {
  if (varEdit.value === null) return;
  if (!validateVarForm()) return;

  if (varEdit.value < 0) {
    if (draft.value.varCount >= 32) return;
    draft.value.vars[draft.value.varCount] = { ...varForm };
    draft.value.varCount += 1;
  } else {
    draft.value.vars[varEdit.value] = { ...varForm };
  }

  varEdit.value = null;
  markDirty();
};

const askRemoveVar = (index: number) => {
  deleteTarget.value = { kind: 'var', index, name: varName(index) };
};

const performRemoveVar = (index: number) => {
  draft.value.vars.splice(index, 1);
  draft.value.vars.push(makeVar());
  draft.value.varCount -= 1;

  for (let i = 0; i < draft.value.pointCount; i++) {
    if (draft.value.points[i].var === index) draft.value.points[i].var = NONE;
    else if (draft.value.points[i].var > index) draft.value.points[i].var -= 1;
  }

  varEdit.value = null;
  markDirty();
};

const confirmDelete = () => {
  const target = deleteTarget.value;
  if (!target) return;

  if (target.kind === 'device') performRemoveDevice(target.index);
  else if (target.kind === 'point') performRemovePoint(target.index);
  else performRemoveVar(target.index);

  deleteTarget.value = null;
};

const writePoint = (index: number) => {
  const point = draft.value.points[index];
  if (!point) return;

  const rawValue = writeDrafts[index] ?? '';
  const text = point.type === TYPE_STRING ? rawValue : '';
  const numeric = point.type === TYPE_STRING ? 0 : toNumber(rawValue, 0);

  onSend(KEY.MODBUS, {
    command: CMD.WRITE,
    writePoint: index,
    writeValue: numeric,
    writeText: text,
  });
};

const sendProfile = (command: TCommand, action: TProfileAction) => {
  if (!profileValid.value || profileLoading.value || profileSending.value) return;

  clearProfileAck();
  profileError.value = '';
  profileMessage.value = '';
  profileSentSnapshot = JSON.stringify(normalizeProfile(draft.value));
  profileSending.value = action;
  profileAckTimer = setTimeout(() => {
    profileAckTimer = null;
    if (!profileSending.value) return;
    profileSending.value = null;
    profileError.value = $t('modbus.profileNoResponse');
  }, 3000);

  onSend(KEY.MODBUSPROFILE, { ...draft.value, command });
};

const onApplyProfile = () => sendProfile(CMD.SET, 'apply');
const onSaveProfile = () => sendProfile(CMD.SAVE, 'save');

const onExport = () => {
  if (profileLoading.value || profileSending.value) return;
  const buffer = struct.set('MODBUSPROFILE', { ...draft.value, command: 0, key: KEY.MODBUSPROFILE });
  const blob = new Blob([buffer], { type: 'application/octet-stream' });
  const url = URL.createObjectURL(blob);
  const link = document.createElement('a');
  link.href = url;
  link.download = 'modbus.bin';
  link.click();
  URL.revokeObjectURL(url);
};

const onImport = async (event: Event) => {
  if (profileLoading.value || profileSending.value) return;
  profileError.value = '';
  const input = event.target as HTMLInputElement;
  const file = input.files?.[0];
  if (!file) return;

  try {
    const buffer = await file.arrayBuffer();
    const decoded = struct.get(buffer);
    if (!decoded || decoded.key !== KEY.MODBUSPROFILE) {
      profileError.value = $t('modbus.importError');
      return;
    }
    draft.value = normalizeProfile(decoded.object as unknown as IModbusProfile);
    markDirty();
  } catch {
    profileError.value = $t('modbus.importError');
  } finally {
    input.value = '';
  }
};

const crc16 = (bytes: number[]) => {
  let crc = 0xffff;
  for (const byte of bytes) {
    crc ^= byte;
    for (let bit = 0; bit < 8; bit++) {
      crc = crc & 1 ? (crc >> 1) ^ 0xa001 : crc >> 1;
    }
  }
  return crc;
};

const parseHex = (value: string) => {
  const clean = value.replace(/0x/gi, '').replace(/[^0-9a-f]/gi, '');
  if (!clean || clean.length % 2 !== 0) return [];
  const bytes: number[] = [];
  for (let i = 0; i < clean.length; i += 2) bytes.push(parseInt(clean.slice(i, i + 2), 16));
  return bytes;
};

const toHex = (bytes: number[]) => bytes.map((byte) => byte.toString(16).toUpperCase().padStart(2, '0')).join(' ');

const baseRequestBytes = () => {
  if (rawForm.request.trim()) return parseHex(rawForm.request);
  return [
    rawForm.slave,
    rawForm.function,
    (rawForm.address >> 8) & 0xff,
    rawForm.address & 0xff,
    0,
    rawForm.count,
  ];
};

const withCrc = (bytes: number[]) => {
  const crc = crc16(bytes);
  return [...bytes, crc & 0xff, (crc >> 8) & 0xff];
};

const rawPreview = computed(() => {
  const bytes = baseRequestBytes();
  if (!bytes.length) return '';
  return toHex(rawForm.autoCrc ? withCrc(bytes) : bytes);
});

const rawFormValid = computed(() => {
  const bytes = baseRequestBytes();
  if (!bytes.length) return false;
  if (!rawForm.autoCrc && bytes.length < 4) return false;
  return rawForm.slave >= 1 && rawForm.slave <= 247 && rawForm.function >= 1 && rawForm.function <= 4;
});

const rawBusy = computed(() => raw.value.status === 1);

const rawResponseHex = computed(() => {
  const bytes = (raw.value.response ?? []).slice(0, raw.value.responseLen ?? 0);
  return bytes.length ? toHex(bytes) : '';
});

const rawExceptionCode = computed(() => {
  if (raw.value.status !== 5) return null;
  const bytes = raw.value.response ?? [];
  return raw.value.responseLen > 2 ? bytes[2] : null;
});

const rawStatusText = computed(() => {
  const labels: Record<number, string> = {
    0: $t('modbus.rawIdle'),
    1: $t('modbus.rawWait'),
    2: $t('modbus.rawOk'),
    3: $t('modbus.rawTimeout'),
    4: $t('modbus.rawCrcError'),
    5: $t('modbus.rawException'),
    6: $t('modbus.rawUnavailable'),
    7: $t('modbus.rawInvalid'),
    8: $t('modbus.rawBusy'),
  };
  return labels[raw.value.status ?? 0] ?? $t('modbus.rawIdle');
});

const rawTone = computed(() => {
  if (raw.value.status === 1) return 'bg-amber-500/15 text-amber-700 dark:text-amber-300';
  if (raw.value.status === 2) return 'bg-green-500/15 text-green-700 dark:text-green-300';
  if (raw.value.status >= 3) return 'bg-red-500/15 text-red-700 dark:text-red-300';
  return 'bg-gray-500/15 text-gray-700 dark:text-gray-300';
});

const onRawBuild = () => {
  rawForm.request = toHex(baseRequestBytes());
};

const onRawSend = () => {
  const bytes = baseRequestBytes();
  if (!bytes.length) return;

  onSend(KEY.MODBUSRAW, {
    command: CMD.SET,
    slave: rawForm.slave,
    function: rawForm.function,
    address: rawForm.address,
    length: rawForm.count,
    autoCrc: rawForm.autoCrc ? 1 : 0,
    request: Array.from({ length: 64 }, (_, i) => bytes[i] ?? 0),
    requestLen: bytes.length,
    response: Array.from({ length: 64 }, () => 0),
    responseLen: 0,
    status: 0,
    reserved: 0,
    elapsed: 0,
  });
};

const onRole = ({ value }: IListItem<number>) => {
  form.role = value;
  dirty.value = true;
};

const onBaud = ({ value }: IListItem<number>) => {
  form.baud = value;
  dirty.value = true;
};

const onParity = ({ value }: IListItem<number>) => {
  form.parity = value;
  dirty.value = true;
};

const onStopBits = ({ value }: IListItem<number>) => {
  form.stopBits = value;
  dirty.value = true;
};

const onAddress = (value: string) => {
  form.address = clamp(value, 1, 247);
  dirty.value = true;
};

const onApply = () => {
  onSend(KEY.MODBUS, {
    ...main.value.modbus,
    role: form.role,
    address: form.address,
    baud: form.baud,
    dataBits: 8,
    parity: form.parity,
    stopBits: form.stopBits,
    command: CMD.SET,
  });
};

const onSave = () => {
  onSend(KEY.MODBUS, {
    ...main.value.modbus,
    role: form.role,
    address: form.address,
    baud: form.baud,
    dataBits: 8,
    parity: form.parity,
    stopBits: form.stopBits,
    command: CMD.SAVE,
  });
};
</script>
